////////////////////////////////////////////////////////////////////////////////
//
//  YOUR QUILL
//
////////////////////////////////////////////////////////////////////////////////

#include <yq/mithril/atom/AtomCDB.hpp>
#include <yq/mithril/atom/AtomInfo.hpp>
#include <yq/mithril/atom/AtomJson.hpp>
#include <yq/mithril/attribute/AttributeJson.hpp>
#include <yq/mithril/class/ClassJson.hpp>
#include <yq/mithril/image/Image.hpp>
#include <yq/mithril/leaf/LeafCDB.hpp>
#include <yq/mithril/leaf/LeafData.hpp>
#include <yq/mithril/leaf/LeafJson.hpp>

#include <yq/typedef/json.hpp>
#include <yq/net/json.hpp>

namespace yq::mithril {
    json json_(Atom x, unsigned options)
    {
        Atom::Info  i   = cdb::info(x);
        json j{
            { "abbr", i.abbr },
            { "brief", i.brief },
            { "icon", i.icon.id },
            { "id", x.id },
            { "key", i.key },
            { "name", i.name }
        };
        
        //if(i.document)
            j["document"]   = i.document.id;
        
        //if(i.leaf)
            j["leaf"]   = i.leaf.id;
        
        //if(i.parent)
            j["parent"] = i.parent.id;
        

        if(options & WANT_CLASSES){
            j["classes"] = json_(cdb::classes(x, Sorted::YES));
        }
        
        if(options & WANT_ATTRIBUTES){
            j["attributes"] = json_(cdb::attributes(x, Sorted::YES));
        }
        
        if(options & WANT_CONTEXT){
            if(i.leaf){
                if(auto m = cdb::merged(i.leaf)){
                    j["context"] = json_(m->context);
                } else {
                    j["context"] = json::array();
                }
            }
        }
        
        return j;
    }

    json json_(const AtomVector& xs, unsigned options)
    {
        json j = json::array();
        for(Atom x : xs)
            j.push_back(json_(x, options));
        return j;
    }
}
