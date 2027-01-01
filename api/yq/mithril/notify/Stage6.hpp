////////////////////////////////////////////////////////////////////////////////
//
//  YOUR QUILL
//
////////////////////////////////////////////////////////////////////////////////

#pragma once


#include <source_location>
#include <functional>

namespace yq::mithril {

    /*! Stage Six Periodic sweep
    
        These are periodic sweeper functions (aka janitorial) that are ran more or less 
        periodically.  (And will run on the scanner/update thread.)
    */
    class Stage6 {
    public:
        static const std::vector<const Stage6*>&    all();
        
        virtual void    invoke() const = 0;
        
        //! Approximate interval to run (in seconds)
        unsigned                        interval() const { return m_interval; }
        const std::source_location&     source() const { return m_source; }
        
    protected:
        Stage6(unsigned interval, const std::source_location&);
        ~Stage6();
        
    private:
        struct Repo;
        static Repo& repo();
        
        unsigned                m_interval;
        std::source_location    m_source;
    };
    
    template <void (*FN)()>
    class SimpleStage6Adapter : public Stage6 {
    public:
    
        SimpleStage6Adapter(unsigned _interval, const std::source_location& sl) : Stage6(_interval, sl)
        {
        }
        
    
        void    invoke() const override
        {
            FN();
        }
    };
    
    template <void (*FN)()>
    void    on_stage6(unsigned interval=60, const std::source_location&sl = std::source_location::current())
    {
        new SimpleStage6Adapter<FN>(interval, sl);
    }

    void    on_stage6(unsigned interval, std::function<void()>, const std::source_location&sl = std::source_location::current());
    void    on_stage6(std::function<void()>, const std::source_location&sl = std::source_location::current());
}
