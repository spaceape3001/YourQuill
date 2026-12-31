////////////////////////////////////////////////////////////////////////////////
//
//  YOUR QUILL
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

#include <yq/core/Logging.hpp>
#include <yq/meta/Meta.hpp>
#include <yq/mithril/wksp/Workspace.hpp>
#include <yq/net/Curl.hpp>
#include <yq/net/HttpStatus.hpp>
#include <yq/net/json.hpp>
#include <yq/net/Url.hpp>
#include <yq/sql/SqlLite.hpp>
#include <yq/text/parse.hpp>

/*
    Utility for configuring a workspace via port number (for the tools)
*/

// to enable the Qt Web Hook...
// #define YQ_TOOL_USE_QT_WEB       1

namespace G {
    uint16_t    port = 0;
};

const uint16_t&             gPort       = G::port;


bool    configureWorkspace(int argc, char* argv[])
{
    using namespace yq;
    using namespace yq::mithril;
    
    if(argc<2){
        yCritical() << "Insufficient arguments, expecting at least one (the port number)\n";
        return false;
    }
    
    Meta::init();
    
    uint16_x        px  = to_uint16(argv[1]);
    if(!px){
        yCritical() << "Bad port number";
        return false;
    }
    
    G::port           = *px;
    
    if(((gPort < 1024) && (gPort != 80) && (gPort != 443)) || (gPort > 49151)){
        yCritical() << "Invalid port number";
        return false;
    }
    
    Url     u{
        .scheme    = "http",
        .host      = "localhost",
        .path      = "/api/wksp/quill",
        .port      = gPort
    };
    
    Curl        contact;
    contact.set_url(u);
    
    HttpStatus hs   = contact.exec();
    if(!isSuccessful(hs)){
        yCritical() << "Unable to query workspace: " << (int) hs << " (" << statusMessage(hs) << ")";
        return false;
    }
   
    nlohmann::json  j   = contact.rx_json();
    std::string where   = j["quill"].get<std::string>();
    if(where.empty()){
        yCritical() << "No meaningful workspace discovered!";
        return false;
    }
    
    wksp::Config        cfg;
    cfg.spec        = where;
    cfg.app         = wksp::App::EDITOR;
    cfg.db_flags    = []() -> int { return SqlLite::ReadOnly; };
    if(!wksp::initialize(cfg))
        return false;
        
    
    //load_plugin_dir("plugin/ystudio");
    return true;
    
}
