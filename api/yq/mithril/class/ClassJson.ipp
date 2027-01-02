////////////////////////////////////////////////////////////////////////////////
//
//  YOUR QUILL
//
////////////////////////////////////////////////////////////////////////////////

#include <yq/mithril/atom/AtomCDB.hpp>
#include <yq/mithril/class/ClassCDB.hpp>
#include <yq/mithril/class/ClassInfo.hpp>
#include <yq/mithril/class/ClassJson.hpp>

#include <yq/net/json.hpp>

namespace yq::mithril {
    json json_(Class x, unsigned int options)
    {
        Class::Info i   = cdb::info(x);
        
        json j{
            { "brief", i.brief },
            { "icon", i.icon.id },
            { "id", x.id },
            { "key", i.key },
            { "name", i.name },
            { "plural", i.plural },
            { "usegraph", i.dep_graph.id }
        };
        
        if(i.category)
            j["category"]   = i.category.id;
            
        if(options & WANT_COUNT)
            j["count"]      = cdb::count_atoms(x);
        return j;
    }
    
    json json_(const ClassVector& xs, unsigned int options)
    {
        json j = json::array();
        for(Class x : xs)
            j.push_back(json_(x, options));
        return j;
    }
}
