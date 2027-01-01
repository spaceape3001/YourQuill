////////////////////////////////////////////////////////////////////////////////
//
//  YOUR QUILL
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

#include <yq/mithril/event/EventJson.hpp>
#include <yq/mithril/event/EventSearch.hpp>

namespace {

    //  -----------------------------------------------------------------------
    //      UTILITIES
    //  -----------------------------------------------------------------------

    //  -----------------------------------------------------------------------
    //      REST API
    //  -----------------------------------------------------------------------

        json p_api_event(WebContext& ctx)
        {
            Event    v   = arg::event(ctx);
            if(!v)
                throw HttpStatus::BadArgument;
            return json_(v);
        }
        
        json p_api_event_key(WebContext& ctx)
        {
            Event    v   = arg::event(ctx);
            if(!v)
                throw HttpStatus::BadArgument;
            json j{
                { "key", cdb::key(v) }
            };
            return j;
        }
        
        json p_api_events(WebContext& ctx)
        {
            EventVector  ret = search(ctx, EVENT);
            return json{
                { "events", json_(ret) }
            };
        }
        
    //  -----------------------------------------------------------------------
    //      PAGES
    //  -----------------------------------------------------------------------
        
    //  -----------------------------------------------------------------------
    //      ADMIN
    //  -----------------------------------------------------------------------

    //  -----------------------------------------------------------------------
    //      DEV
    //  -----------------------------------------------------------------------

        void    p_dev_events(WebHtml& h)
        {
            h.title() << "All Events";
            dev_table(h, all_events(Sorted::YES));
        }


    //  -----------------------------------------------------------------------
    //      REGISTRATION
    //  -----------------------------------------------------------------------

        void reg_event_pages()
        {
            reg_webpage<p_api_event>("/api/event").argument("ID", "Event ID");
            reg_webpage<p_api_event_key>("/api/event/key").argument("ID", "Event ID");
            reg_webpage<p_api_events>("/api/events");

            reg_webpage<p_dev_events>("/dev/events");

            reg_webtemplate("/calendar", wksp::shared("www/calendar.ht"sv));
            //reg_webtemplate("/event", wksp::shared("www/event.ht"sv));
            //reg_webtemplate("/events", wksp::shared("www/events.ht"sv));
        }
}
