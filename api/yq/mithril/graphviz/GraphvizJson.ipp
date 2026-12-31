////////////////////////////////////////////////////////////////////////////////
//
//  YOUR QUILL
//
////////////////////////////////////////////////////////////////////////////////

#include <yq/mithril/graphviz/Graphviz.hpp>
#include <yq/mithril/graphviz/GraphvizCDB.hpp>
#include <yq/mithril/graphviz/GraphvizInfo.hpp>
#include <yq/mithril/graphviz/GraphvizJson.hpp>
#include <yq/net/json.hpp>

namespace yq::mithril {
    json json_(Graphviz x)
    {
        Graphviz::Info i = cdb::info(x);
        json j{
            { "html", i.html },
            { "id", x.id },
            { "key", i.key },
            { "name", i.name }
        };
        return j;
    }
    
    json json_(const GraphvizVector& xs)
    {
        json j = json::array();
        for(Graphviz x : xs)
            j.push_back(json_(x));
        return j;
    }
}
