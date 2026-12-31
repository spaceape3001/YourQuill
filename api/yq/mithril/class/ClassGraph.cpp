////////////////////////////////////////////////////////////////////////////////
//
//  YOUR QUILL
//
////////////////////////////////////////////////////////////////////////////////

#include "ClassGraph.hpp"

#include <yq/mithril/errors.hpp>
#include <yq/mithril/bit/NKI.hpp>
#include <yq/mithril/class/ClassCDB.hpp>
#include <yq/mithril/graphviz/Graphviz.hpp>
#include <yq/mithril/graphviz/GraphvizBuilder.hpp>
#include <yq/mithril/wksp/CacheQuery.hpp>
#include <yq/text/format.hpp>
#include <format>

namespace yq::mithril {
    namespace {
        void    add_dep_nodes(ClassGraph& cg, Class c, uint16_t baseCnt, uint16_t deriveCnt)
        {
            static thread_local CacheQuery s1("SELECT class FROM " TBL_CLASS_DEPEND " WHERE base=? AND hops <= ?");
            static thread_local CacheQuery s2("SELECT base FROM " TBL_CLASS_DEPEND " WHERE class=? AND hops <= ?");

            for(Class d : s1.vec<Class>(c.id, deriveCnt))
                cg.nodes.insert(d);

            for(Class b : s2.vec<Class>(c.id, baseCnt))
                cg.nodes.insert(b);
        }
        
        void    add_dep_edges(ClassGraph& cg)
        {
            static thread_local CacheQuery s3("SELECT base FROM " TBL_CLASS_DEPEND " WHERE class=? AND hops=0");
            
            for(Class c2 : cg.nodes){
                for(Class b : s3.vec<Class>(c2.id)){
                    if(!cg.nodes.contains(b))
                        continue;
                    cg.edges.insert({ c2, b });
                }
            }
        }
    }
    
    
    ClassGraph  class_dep_graph(all_k)
    {
        ClassGraph ret;
        
        ret.nodes   = cdb::all_classes_set();
        
        static thread_local CacheQuery s("SELECT class,base FROM " TBL_CLASS_DEPEND " WHERE hops=0");
        auto af = s.af();
        s.exec();
        while(s.step() == SQResult::Row)
            ret.edges.insert(ClassPair{ s.v_uint64(2), s.v_uint64(1) });
        
        return ret;
    }

    ClassGraph  class_dep_graph(Class c, uint16_t baseCnt, uint16_t deriveCnt)
    {
        ClassGraph ret;
        if(!c)
            return ret;
        
        ret.focus.insert(c);
        ret.nodes.insert(c);
        add_dep_nodes(ret, c, baseCnt, deriveCnt);
        add_dep_edges(ret);
        return ret;
    }

    ClassGraph  class_dep_graph(const ClassSet&cs, uint16_t baseCnt, uint16_t deriveCnt)
    {
        ClassGraph ret;
        
        for(Class c : cs){
            if(!c)
                continue;
            ret.focus.insert(c);
            ret.nodes.insert(c);
            add_dep_nodes(ret, c, baseCnt, deriveCnt);
        }
        
        add_dep_edges(ret);
        return ret;
    }

    //  ////////////////////////////////////////////////////////////////

    namespace {
        Expect<Graphviz::Builder> _build(const ClassGraph& cgraph, const ClassGraphOptions& options)
        {
            Graphviz::Builder           gbuild(options.graph.name);
            
            gbuild.set_layout(options.graph.layout);
            gbuild.m_bgcolor            = options.graph.style.bgcolor;
            
            std::map<Class,std::string>     nodes;

            for(Class cls : cgraph.nodes){
                auto nki    = cdb::nki(cls);
                std::string id;
                if(options.nodes.keys)
                    id = nki.key;
                else
                    id = to_string(cls.id);
                nodes[cls] = id;
                
                auto& node  = gbuild.node( id, nki.name );

                if(options.url.keys){
                    node.url    = std::vformat(options.url.fmt, std::make_format_args(nki.key));
                } else {
                    node.url    = std::vformat(options.url.fmt, std::make_format_args(id));
                }
                
                if(cgraph.focus.contains(cls) && options.focus.style.enabled){
                    node.bgcolor    = options.focus.style.bgcolor;
                    node.fgcolor    = options.focus.style.fgcolor;
                } else if(options.nodes.style.enabled){
                    node.bgcolor    = options.nodes.style.bgcolor;
                    node.fgcolor    = options.nodes.style.fgcolor;
                }
            }
                
            for(auto & itr : cgraph.edges){
                auto from = nodes.find(itr.first);
                if(from == nodes.end())
                    continue;

                auto to = nodes.find(itr.second);
                if(to == nodes.end())
                    continue;
                    
                auto& edge = gbuild.edge(from->second, to->second);
                if(options.edges.style.enabled){
                    edge.color  = options.edges.style.fgcolor;
                }
            }
            
            return gbuild;
        }
    }

    Expect<std::string> make_dot(const ClassGraph& cgraph, const ClassGraphOptions& options)
    {
        auto xgb    = _build(cgraph, options);
        if(!xgb)
            return unexpected(xgb.error());
        return xgb -> make_dot();
    }
    
    Expect<Graphviz>    make_graphviz(const ClassGraph& cgraph, const ClassGraphOptions& options)
    {
        auto xgb    = _build(cgraph, options);
        if(!xgb)
            return unexpected(xgb.error());
        return xgb -> build();
    }
}
