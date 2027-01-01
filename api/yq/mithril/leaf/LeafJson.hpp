////////////////////////////////////////////////////////////////////////////////
//
//  YOUR QUILL
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

#include <yq/typedef/json.hpp>
#include <yq/mithril/preamble.hpp>

namespace yq::mithril {
    struct Context;
    
    json json_(const Context&);
    json json_(const std::vector<Context>&);
    json json_(Leaf);
    json json_(Leaf, all_k);
    json json_(const LeafVector&);
}
