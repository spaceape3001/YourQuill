////////////////////////////////////////////////////////////////////////////////
//
//  YOUR QUILL
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

#include <yq/core/Expect.hpp>
#include <yq/mithril/class/Class.hpp>
#include <yq/mithril/enum/LayoutDirection.hpp>

namespace yq::mithril {
    struct ClassGraph {
        ClassSet        nodes;
        ClassPairSet    edges;
        ClassSet        focus;
        bool            directed    = true;
    };
    
    ClassGraph  class_dep_graph(all_k);
    ClassGraph  class_dep_graph(Class, uint16_t baseCnt = UINT16_MAX, uint16_t deriveCnt = 1);
    ClassGraph  class_dep_graph(const ClassSet&, uint16_t baseCnt = UINT16_MAX, uint16_t deriveCnt = 1);
    
    struct ClassGraphOptions {
        struct style_t {
            std::string         bgcolor, fgcolor;
            bool                enabled = false;
        };
        
        struct {
            style_t             style;
        }   edges;
        
        struct  {
            style_t             style;
        } focus;
        
        struct  {
            std::string         name    = "class_graph";
            LayoutDirection     layout  = LayoutDirection::BottomToTop;
            style_t             style;
        } graph;
        
        struct {
            //! TRUE to enable keys for IDs (instead of integers)
            bool                keys    = false;
            style_t             style;
        } nodes;
        
        struct {
            //! URL pattern (passed into std::format)
            std::string        fmt             = "/class?id={}";

            //! TRUE to send keys for the url
            bool               keys            = false;
        } url;
    };
    
    Expect<std::string> make_dot(const ClassGraph&, const ClassGraphOptions& opts={});
    Expect<Graphviz>    make_graphviz(const ClassGraph&, const ClassGraphOptions& opts={});
}

    #if 0
    
    struct ClassDepData {
    };
    
    struct ClassDepData {
        ClassHopLookup      fwd, rev;
        ClassSet            all;
        
    };
    
    struct ClassDepOptions {
        using focus_spec_t  = std::variant<std::monostate, Class, ClassVector>;
        
        uint16_t            depth_base      = UINT16_MAX;
        uint16_t            depth_derived   = UINT16_MAX;
        
        focus_spec_t        focus;
        
        bool                focus_style_override    = false;
        std::string         focus_bgcolor;
        std::string         focus_fgcolor;
        
        //! TRUE to use keys for IDs (may be slower to generate)
        bool                graph_keys          = false;
        
        LayoutDirection     graph_layout          = LayoutDirection::LeftToRight;
        std::string         graph_name            = "classdeps";
    
    
        std::string         node_bgcolor;
        std::string         node_fgcolor;
        bool                node_style_override = false;
    
        //! URL pattern (passed into std::format)
        std::string         url_fmt             = "/class?id={}";

        //! TRUE to send keys for the url
        bool                url_keys            = false;
    };
    
    Expect<std::string> class_dep_dot(const Class::UseMMap&, const ClassDepOptions& options={});
    Expect<Graphviz>    class_dep_graph(const Class::UseMMap&, const ClassDepOptions& options={});
}
    #endif
