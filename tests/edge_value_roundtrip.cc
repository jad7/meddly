#include "meddly/edge_value.h"
#include "meddly/io.h"

#include <iostream>
#include <limits>
#include <sstream>

template<class T>
bool roundtrip(T value)
{
    MEDDLY::edge_value before(value), after;
    std::ostringstream text;
    MEDDLY::ostream_output out(text);
    before.write(out);
    std::istringstream encoded(text.str());
    MEDDLY::istream_input in(encoded);
    after.read(in);
    return static_cast<T>(after) == value;
}

int main()
{
    const bool ok = roundtrip(1.23456788f)
        && roundtrip(1.2345678901234567)
        && roundtrip(std::numeric_limits<float>::min())
        && roundtrip(std::numeric_limits<double>::min());
    if (!ok) std::cerr << "edge values changed during serialization\n";
    return ok ? 0 : 1;
}
