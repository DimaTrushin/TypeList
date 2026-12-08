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


def program(words):
    for word in words:
        if re.match(r"^[A-Za-z_][A-Za-z0-9_]*=", word):
            continue
        return word.rsplit("/", 1)[-1]
    return ""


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
