#!/opt/homebrew/bin/python3
# Rejects shell commands that would either wait for manual approval
# (server commands of the wrong shape) or break the project rules.
# A rejection reaches the agent immediately, so it never blocks.
import json
import re
import shlex
import sys

SERVER = re.compile(r"infra-dev")
SERVER_TOOLS = {"ssh", "scp", "rsync"}
LOCAL_BUILD = re.compile(
    r"^(cmake|ninja|make|ctest|c\+\+|cc|gcc(-\d+)?|g\+\+(-\d+)?"
    r"|clang(-\d+)?|clang\+\+(-\d+)?)$")
OPERATORS = {"&&", "||", ";", "|", "&", "|&", ";;", "(", ")"}

SERVER_HINT = (
    "Server commands are auto-approved only when every command in the line "
    "starts with ssh, scp or rsync. No cd, for, chmod, variables or local "
    "commands before or between them. Use absolute local paths instead of "
    "cd, one server per Shell call, run local steps (chmod, awk, git) in a "
    "separate Shell call, and put remote logic inside the quoted ssh "
    "argument or a script under ~/projects/bench-agent/<name>/scripts/.")


def segments(command):
    lexer = shlex.shlex(command, posix=True, punctuation_chars=True)
    lexer.whitespace_split = True
    current = []
    for token in lexer:
        if token in OPERATORS:
            if current:
                yield current
            current = []
        else:
            current.append(token)
    if current:
        yield current


SHELL_WORDS = {"if", "then", "else", "elif", "fi", "do", "done", "while",
               "until", "for", "in", "case", "esac", "{", "}", "!", "[[",
               "]]"}
# On a server these run only through ~/projects/bench-agent/bin/heavy,
# which puts them into agents.slice (the CPU and memory cap of all agents).
REMOTE_HEAVY = re.compile(
    r"^(cmake|ninja|make|ctest|c\+\+|cc|gcc(-\d+)?|g\+\+(-\d+)?"
    r"|clang(-\d+)?|clang\+\+(-\d+)?|ld|lld|valgrind|perf|bash|sh|zsh|dash"
    r"|python\d*(\.\d+)?|perl|env|nice|ionice|timeout|time|xargs|parallel"
    r"|systemd-run|nohup|setsid|disown|exec|eval|source|\.|watch|screen"
    r"|tmux|at|batch|docker|podman|stress|stress-ng)$")
REMOTE_FORBIDDEN = {"systemctl", "pkill", "killall", "sleep", "crontab"}

HEAVY_HINT = (
    "On a server, builds, ctest, benchmarks, valgrind and any script run "
    "only in the foreground through ~/projects/bench-agent/bin/heavy "
    "[--exclusive] [--mem NG<=40] [--time S<=1800] -- command, which caps "
    "all agents together (agents.slice); parallel builds inside a heavy job "
    "are fine. No '&', nohup, setsid or parallel jobs in the ssh command. "
    "heavy waits for room by itself; if it refuses, retry later; never work "
    "around it. Other users share these servers.")


def program_index(words):
    for i, word in enumerate(words):
        if re.match(r"^[A-Za-z_][A-Za-z0-9_]*=", word):
            continue
        if word in SHELL_WORDS:
            continue
        return i
    return None


def program(words):
    i = program_index(words)
    return "" if i is None else words[i].rsplit("/", 1)[-1]


def remote_command(words):
    """The command string that ssh runs on the server, or None."""
    i = program_index(words)
    if i is None or words[i].rsplit("/", 1)[-1] != "ssh":
        return None
    rest = words[i + 1:]
    j = 0
    while j < len(rest) and rest[j].startswith("-"):
        j += 2 if re.match(r"^-[bcDEeFIiJLlmOopQRSWw]$", rest[j]) else 1
    return " ".join(rest[j + 1:]) if len(rest) > j + 1 else None


def remote_verdict(command):
    if ".config/systemd" in command or "agents.slice" in command:
        return "Agents must not touch the systemd setup of the servers."
    inner = re.findall(r"\$\(([^()]*)\)|`([^`]*)`", command)
    texts = [command] + [a or b for a, b in inner]
    for text in texts:
        try:
            parts = list(segments(text))
        except ValueError:
            return "Cannot parse the remote command. " + HEAVY_HINT
        lexer = shlex.shlex(text, posix=True, punctuation_chars=True)
        lexer.whitespace_split = True
        try:
            tokens = list(lexer)
        except ValueError:
            return "Cannot parse the remote command. " + HEAVY_HINT
        if "&" in tokens:
            return "Background '&' on a server is forbidden. " + HEAVY_HINT
        for words in parts:
            name = program(words)
            if name == "heavy":
                continue
            if name in REMOTE_FORBIDDEN:
                return ("'" + name + "' is forbidden on a server. " +
                        HEAVY_HINT)
            i = program_index(words)
            if REMOTE_HEAVY.match(name) or (i is not None and
                                            "/" in words[i]):
                return ("'" + name + "' must run through heavy. " +
                        HEAVY_HINT)
    return None


def verdict(command):
    try:
        parts = list(segments(command))
    except ValueError:
        parts = None

    if SERVER.search(command):
        if parts is None:
            return "Cannot parse this server command. " + SERVER_HINT
        bad = [program(p) for p in parts if program(p) not in SERVER_TOOLS]
        if bad:
            return ("This server command contains '" + bad[0] + "'. " +
                    SERVER_HINT)
        for words in parts:
            remote = remote_command(words)
            if remote is not None:
                reason = remote_verdict(remote)
                if reason is not None:
                    return reason

    for words in parts or []:
        name = program(words)
        if LOCAL_BUILD.match(name):
            return ("Never compile on the Mac: '" + name + "' must run on "
                    "infra-dev-9 or infra-dev-7 inside ssh.")
        if name in ("pkill", "killall"):
            return ("Never kill by pattern: kill only explicit PIDs you "
                    "started.")
        if name == "sleep":
            return "Never sleep inside commands: use the AwaitShell tool."
    return None


def main():
    try:
        command = json.load(sys.stdin).get("command", "")
    except ValueError:
        command = ""
    reason = verdict(command)
    if reason is None:
        # No opinion: the usual approval rules still apply.
        print("{}")
        return
    print(json.dumps({
        "permission": "deny",
        "user_message": "Blocked by shell-policy hook: " + reason,
        "agent_message": "Rejected by the project shell policy hook, nothing "
                         "was executed. " + reason + " Fix the command and "
                         "retry; do not ask for approval.",
    }))


main()
