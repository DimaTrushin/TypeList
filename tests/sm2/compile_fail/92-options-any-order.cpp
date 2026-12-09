// EXPECT: compile
// The options after the table in any order.
#include "common.h"

namespace SM2 = ext::SM2;

static_assert(isChecked<BasicTable, SM2::Data<Name, Counter>,
                        SM2::QueueCapacity<4>, SM2::Context<int>>);
static_assert(isChecked<BasicTable, SM2::Context<int>, SM2::QueueCapacity<1>,
                        SM2::Data<Name, Counter>>);
static_assert(isChecked<BasicTable, SM2::DeducedData, SM2::Context<>>);
static_assert(isChecked<BasicTable, SM2::QueueCapacity<2>, SM2::DeducedData>);
static_assert(isChecked<BasicTable, SM2::Context<Name>, SM2::Data<Counter>>);
