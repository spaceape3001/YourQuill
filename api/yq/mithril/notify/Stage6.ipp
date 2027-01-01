////////////////////////////////////////////////////////////////////////////////
//
//  YOUR QUILL
//
////////////////////////////////////////////////////////////////////////////////

#include "Stage6.hpp"

namespace yq::mithril {

    struct Stage6::Repo {
        std::vector<const Stage6*> all;
    };
    
    Stage6::Repo& Stage6::repo()
    {
        static Repo s_ret;
        return s_ret;
    }
    
    const std::vector<const Stage6*>& Stage6::all()
    {
        return repo().all;
    }
    

    Stage6::Stage6(unsigned interval, const std::source_location& sl) : m_interval(interval), m_source(sl)
    {
        repo().all.push_back(this);
    }
    
    Stage6::~Stage6()
    {
    }

}
