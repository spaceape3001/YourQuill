////////////////////////////////////////////////////////////////////////////////
//
//  YOUR QUILL
//
////////////////////////////////////////////////////////////////////////////////

#include "configure_workspace.ipp"

#include <yq/core/BasicApp.hpp>
#include <yq/core/Logging.hpp>
#include <yq/mithril/class/ClassArg.hpp>
#include <yq/mithril/class/ClassCDB.hpp>
#include <yq/mithril/class/ClassGraph.hpp>
#include <iostream>

using namespace yq;
using namespace yq::mithril;

int main(int argc, char* argv[])
{
    log_to_std_error();
    yq::Meta::init();
    BasicApp args(argc, argv);
    yq::Meta::init();
    
    if(!configureWorkspace(argc, argv))
        return -1;
    yq::Meta::freeze();
    
    ClassSet             classes;
    for(int n = 2; n<argc; ++n){
        Class   cls     = arg::class_(argv[n]);
        if(!cls){
            yError() << "Bad class spec: '" << argv[n] << "'";
            return -1;
        }
        
        classes.insert(cls);
    }

    ClassGraph          cgraph;
    if(classes.empty()){
        cgraph          = class_dep_graph(ALL);
    } else {
        cgraph          = class_dep_graph(classes);
    }

    
    ClassGraphOptions   opts;
    opts.nodes.keys     = true;
    opts.url.fmt        = "/class?key={}";
    
    auto x = make_dot(cgraph, opts);
    if(!x){
        yError() << "Unable to create graph: " << x.error().message();
        return -1;
    }
    
    std::cout << *x;
    return 0;
}
