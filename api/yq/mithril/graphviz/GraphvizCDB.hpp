////////////////////////////////////////////////////////////////////////////////
//
//  YOUR QUILL
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

#include <yq/mithril/preamble.hpp>
#include <vector>
#include <yq/mithril/graphviz/Graphviz.hpp>

namespace yq::mithril {
    struct Graphviz;
    namespace cdb {
        std::vector<Graphviz>   all_graphvizs(Sorted sorted=Sorted{});
        size_t                  all_graphvizs_count();
        Graphviz                db_graphviz(std::string_view dot_data, std::string_view name);
        void                    db_retire(Graphviz, unsigned expire=60);
        void                    db_sweep(graphviz_k);
        
        ByteArray               dot_bytes(Graphviz);
        size_t                  dot_size(Graphviz);
        std::string             dot_text(Graphviz);
        bool                    exists(Graphviz);
        bool                    exists_graphviz(uint64_t);
        Graphviz                graphviz(uint64_t);
        ByteArray               html_bytes(Graphviz);
        size_t                  html_size(Graphviz);
        std::string             html_text(Graphviz);
        Graphviz::Info          info(Graphviz);
        std::string             key(Graphviz);
        std::string             name(Graphviz);
        ByteArray               svg_bytes(Graphviz);
        size_t                  svg_size(Graphviz);
        std::string             svg_text(Graphviz);
    }
}
