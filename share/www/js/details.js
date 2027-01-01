if(!window.detailsJS){
    window.detailJS = true;
    
    var attrTable   = document.getElementById("AttributeTable");
    var headerTable = null;

    var contextDiv  = null;

    // If present... table of iamges...
    var images  = document.getElementById("images");

    // If present, a generic image
    var image   = document.getElementById("image");

    // If present... a bio image
    var bioImg  = document.getElementById("bioImage");

    // If present... a flag image
    var flagImg = document.getElementById("flagImage");

    var apiUrl  = null;

    var pageData    = null;

    const params    = new URLSearchParams(window.location.search);
    const ID        = params.get('id');

    var classList   = [];

    function run(api, parse, done = emptyLambda ){
        apiUrl  = api;
        
        fetch(pathRewrite(window.location, api))
            .then((response) => response.json())
            .then((data) => 
            {
                pageData    = parse(data);
                
                let title = document.getElementById("title");
                if(title != null){
                    title.innerText         = pageData.title();
                }
                document.title          = pageData.title();
                done(pageData);
            }
        );
        
    }

    function keyValue(table, key, value, id=null) {
        let tr = document.createElement('tr');
        let th = document.createElement('th');
        th.setAttribute('align', 'left');
        th.innerText = key;
        tr.appendChild(th);
        let td = document.createElement('td');
        if(id != null)
            td.setAttribute("id", id);
        
        td.innerText = value;
        tr.appendChild(td);
        table.appendChild(tr);
    }

    function atomHeader(data) {
        if(headerTable == null){
            headerTable  = document.getElementById("AtomHeader");
            if(headerTable == null){
                let ad  = document.getElementById("Header");
                if(ad == null)
                    return;
                headerTable   = document.createElement("table");
                headerTable.setAttribute("id", "AtomHeader");
                ad.appendChild(headerTable);
            }
        }
        
        headerTable.replaceChildren();  // clear
        keyValue(headerTable, 'ID', ID);
        keyValue(headerTable, 'Key', data.key);
        keyValue(headerTable, 'Brief', data.brief());
        keyValue(headerTable, 'Classes', '', 'AtomClasses');

        let url = pathRewrite(window.location, "/api/classes", "atom=" + ID);
        fetch(url)
            .then((response) => response.json())
            .then((data) =>  {
                let x = document.getElementById('AtomClasses');
                x.replaceChildren();
                
                classList = toClasses(data.classes);

                let a = document.createElement('a');
                a.setAttribute('href', pathRewrite(window.location, '/atom', "id="+ID));
                a.innerText = '(Atom)';
                x.appendChild(a);

                let f = true;
                for(const n in classList){
                    x.appendChild(document.createTextNode(", "));
                    
                    let u = null;
                    k   = classList[n].key;
                    
                    if(k == 'Book')
                        u = '/book';
                    if(k == "Character")
                        u = '/character';
                    if(k == 'Entity')
                        u = '/entity';
                    if(k == 'Event')
                        u = '/event';
                    if(k == 'Game')
                        u = '/game';
                    if(k == 'Group')
                        u = '/group';
                    if(k == 'Organization')
                        u = '/organization';
                    if(k == 'Place')
                        u = '/Place';

                    if(u != null){
                        a = document.createElement('a');
                        a.setAttribute('href', pathRewrite(window.location, u, "id="+ID));
                        a.innerText = classList[n].title();
                        x.appendChild(a);
                    } else {
                        var s = document.createElement('span');
                        s.innerText = classList[n].title();
                        x.appendChild(document.createTextNode(classList[n].title()));
                    }
                }
            }
        );
    }

    function classHeader(data){
        if(headerTable == null){
            headerTable  = document.getElementById("ClassHeader");
            if(headerTable == null){
                let ad  = document.getElementById("Header");
                if(ad == null)
                    return;
                headerTable   = document.createElement("table");
                headerTable.setAttribute("id", "ClassHeader");
                ad.appendChild(headerTable);
            }
        }
        
        headerTable.replaceChildren();  // clear
        keyValue(headerTable, 'ID', ID);
        keyValue(headerTable, 'Key', data.key);
        keyValue(headerTable, 'Name', data.data.name);
        keyValue(headerTable, 'Brief', data.brief());
    }

    function tagHeader(data){
        if(headerTable == null){
            headerTable  = document.getElementById("TagHeader");
            if(headerTable == null){
                let ad  = document.getElementById("Header");
                if(ad == null)
                    return;
                headerTable   = document.createElement("table");
                headerTable.setAttribute("id", "TagHeader");
                ad.appendChild(headerTable);
            }
        }
        
        headerTable.replaceChildren();  // clear
        keyValue(headerTable, 'ID', ID);
        keyValue(headerTable, 'Key', data.key);
        keyValue(headerTable, 'Name', data.data.name);
        keyValue(headerTable, 'Brief', data.brief());
    }


    function atomAttributes(done = renderAttributes){
        if(ID == null)
            return;
        let url = pathRewrite(window.location, "/api/attributes", "atom=" + ID);
        fetch(url)
            .then((response) => response.json())
            .then((data) =>  {
                done(data.attributes);
            }
        );
    }

    function renderAttributes(attrList){
        if(attrTable == null){
            let ad  = document.getElementById("Attributes");
            if(ad == null)
                return;

            headerSpan(ad, "AttributeSpan", "Attributes");

            let adiv    = document.createElement("div");
            adiv.setAttribute("id", "AttributeDiv");
            ad.appendChild(adiv);
            
            attrTable   = document.createElement("table");
            attrTable.setAttribute("id", "AttributeTable");
            adiv.appendChild(attrTable);
            
            new ToggledVisibility("AttributeSpan", "AttributeDiv");
        }
        attrTable.replaceChildren();
        for( const n in attrList){
            keyValue(attrTable, attrList[n].key, attrList[n].value);
        }
    }

    function ensureAtomContext() {
        if(contextDiv == null){
            contextDiv  = document.getElementById("AtomContext");
            if(contextDiv == null){
                cdiv    = document.getElementById("Context");
                if(cdiv == null){
                    console.log("No context (try 3) -- abort");
                    return ;
                }
                cdiv.replaceChildren();
                
                let spn    = document.createElement("span");
                spn.setAttribute("id", "ContextSpan");
                spn.style.display   = "inline";
                cdiv.appendChild(spn);
                
                let h2  = document.createElement("H2");
                h2.innerText    = "Context";
                h2.style.display    = "inline";
                cdiv.appendChild(h2);
                
                contextDiv  = document.createElement("div");
                contextDiv.setAttribute("id", "ContextDiv");
                cdiv.appendChild(contextDiv);
                
                new ToggledVisibility("ContextSpan", "ContextDiv");
            }
        }
    }


    function atomContext(done = emptyLambda){
        ensureAtomContext();
        if(contextDiv == null)
            return;

        if(ID == null){
            contextDiv.innerText = "No ID!";
            return;
        }

        if(pageData.data.leaf){
            contextDiv.innerText = "loading....";
            let url = pathRewrite(window.location, "/api/leaf/data", "leaf=" + pageData.data.leaf);

            fetch(url)
                .then((response) => response.json())
                .then((data) =>  {
                    writeAtomContext(data.context);
                }
            );
        } else {
            contextDiv.innerText = "Not something with context";
        }
        
    }

    function writeAtomContext(contextList) {
        ensureAtomContext();
        contextDiv.replaceChildren();
        for(const n in contextList){
            contextDiv.innerText += contextList[n].data;
        }
    }
}
