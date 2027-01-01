////////////////////////////////////////////////////////////////////////////////
//
//  YOUR QUILL
//
////////////////////////////////////////////////////////////////////////////////

#include "Graphviz.hpp"
#include "GraphvizCDB.hpp"
#include "GraphvizInfo.hpp"
#include <yq/mithril/util/Rolex.hpp>
#include <yq/mithril/wksp/CacheQuery.hpp>

namespace yq::mithril::cdb {
    std::vector<Graphviz>      all_graphvizs(Sorted sorted)
    {
        static thread_local CacheQuery s("SELECT id FROM Graphvizs");
        return s.vec<Graphviz>();
    }
    
    size_t                  all_graphvizs_count()
    {
        static thread_local CacheQuery s("SELECT COUNT(1) FROM Graphvizs");
        return s.size();
    }
    
    Graphviz                db_graphviz(std::string_view dot_data, std::string_view name)
    {
        std::string     html        = Graphviz::dot2html(dot_data);
        std::string     svg         = Graphviz::dot2svg(dot_data);
    
        static thread_local CacheQuery i("INSERT INTO Graphvizs (name, dot, html, svg) VALUES (?,?,?,?)");
        auto i_af = i.af();
        i.bind(1, name);
        i.bind(2, dot_data);
        i.bind(3, html);
        i.bind(4, svg);
        
        if(is_good(i.step(false))){
            return Graphviz((uint64_t) i.last_id());
        } else
            return Graphviz();
    }
    
    void         db_retire(Graphviz g, unsigned expire)
    {
        static thread_local CacheQuery u("UPDATE Graphvizs SET expire=? WHERE id=?");
        u.exec(clock_seconds() + expire, g.id);
    }

    void                    db_sweep(graphviz_k)
    {
        static thread_local CacheQuery d("DELETE FROM Graphvizs WHERE (expire > 0) AND (expire < ?)");
        d.exec(clock_seconds());
    }

    ByteArray               dot_bytes(Graphviz g)
    {
        static thread_local CacheQuery s("SELECT dot FROM Graphvizs WHERE id=?");
        return s.bytes(g.id);
    }
    
    size_t                  dot_size(Graphviz g)
    {
        static thread_local CacheQuery s("SELECT LENGTH(dot) FROM Graphvizs WHERE id=?");
        return s.size(g.id);
    }

    std::string             dot_text(Graphviz g)
    {
        static thread_local CacheQuery s("SELECT dot FROM Graphvizs WHERE id=?");
        return s.str(g.id);
    }
    
    bool                    exists(Graphviz g)
    {
        return exists_graphviz(g.id);
    }
    
    bool                    exists_graphviz(uint64_t i)
    {
        static thread_local CacheQuery s("SELECT 1 FROM Graphvizs WHERE id=? LIMIT 1");
        return s.present(i);
    }
    
    Graphviz                graphviz(uint64_t i)
    {
        return exists_graphviz(i) ? Graphviz{i} : Graphviz{};
    }
    
    ByteArray               html_bytes(Graphviz g)
    {
        static thread_local CacheQuery s("SELECT html FROM Graphvizs WHERE id=?");
        return s.bytes(g.id);
    }

    size_t                  html_size(Graphviz g)
    {
        static thread_local CacheQuery s("SELECT LENGTH(html) FROM Graphvizs WHERE id=?");
        return s.size(g.id);
    }

    std::string             html_text(Graphviz g)
    {
        static thread_local CacheQuery s("SELECT html FROM Graphvizs WHERE id=?");
        return s.str(g.id);
    }

    Graphviz::Info          info(Graphviz g)
    {
        static thread_local CacheQuery s("SELECT name, html FROM Graphvizs WHERE id=?");
        auto s_af = s.af();
        s.bind(1, g.id);
        Graphviz::Info ret;
        if(s.step() == SQResult::Row){
            ret.key     = key(g); // s.v_string(1);
            ret.name    = s.v_string(1);
            ret.html    = s.v_string(2);
        }
        return ret;
    }
    
    std::string             key(Graphviz)
    {
        return std::string(); // TODO
    }
    
    std::string             name(Graphviz g)
    {
        static thread_local CacheQuery s("SELECT name FROM Graphvizs WHERE id=?");
        return s.str(g.id);
    }
    
    ByteArray               svg_bytes(Graphviz g)
    {
        static thread_local CacheQuery s("SELECT svg FROM Graphvizs WHERE id=?");
        return s.bytes(g.id);
    }

    size_t                  svg_size(Graphviz g)
    {
        static thread_local CacheQuery s("SELECT LENGTH(svg) FROM Graphvizs WHERE id=?");
        return s.size(g.id);
    }

    std::string             svg_text(Graphviz g)
    {
        static thread_local CacheQuery s("SELECT svg FROM Graphvizs WHERE id=?");
        return s.str(g.id);
    }
}
