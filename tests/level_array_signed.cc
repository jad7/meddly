#include <meddly/meddly.h>
#include <meddly/arrays.h>
#include <iostream>

int main()
{
    MEDDLY::level_array levels(2);
    levels.expand(3);
    levels.set(0, -128);
    levels.set(1, -1);
    levels.set(2, 127);
    if (levels.get(0) != -128 || levels.get(1) != -1 || levels.get(2) != 127) {
        std::cerr << "level_array lost the sign of a level\n";
        return 1;
    }
    MEDDLY::initialize();
    int bounds[] = {2};
    auto* domain = MEDDLY::domain::createBottomUp(bounds, 1);
    auto* forest = MEDDLY::forest::create(domain, MEDDLY::RELATION,
        MEDDLY::range_type::BOOLEAN, MEDDLY::edge_labeling::MULTI_TERMINAL);
    {
        MEDDLY::dd_edge edge(forest);
        MEDDLY::minterm term(forest);
        term.setVars(1, 0, 1);
        term.setValue(true);
        term.buildFunction(false, edge);
        MEDDLY::rangeval result;
        edge.evaluate(term, result);
        if (!static_cast<bool>(result)) return 1;
    }
    MEDDLY::forest::destroy(forest);
    MEDDLY::domain::destroy(domain);
    MEDDLY::cleanup();
    return 0;
}
