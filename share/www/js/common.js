"use strict";

//	CONSTANTS/ENUMERATIONS

const TableLayout = Object.freeze({
	VertFirst:1,
	WrapHorz:2,
	Detailed:3
});

////////////////////////////////////////////////////////////////////////////////

function extractLeafData(){
	
	var url = new URL(window.location.toString());
	url.pathname = "/api/leaf";
	return fetchJSON(url);
};


function fetchJSON(url) {
    return fetch(url)
        .then(response => response.json())
        .catch((error) => {
            console.log(error);
        });
}

function pathRewrite(url, path, query=null){
	var ret = new URL(url.toString());
	ret.pathname = path;
	if(query != null)
		ret.search	= query;
	return ret;
}


function thumbnail(x, icon, obj = false)
{
    var img	= document.createElement("img");
    var url = pathRewrite(window.location, "/thumbnail");
    url.search = "id=" + icon;
    img.setAttribute("src", url.toString());
    img.setAttribute("class", "icon");
    x.appendChild(img);
}


////////////////////////////////////////////////////////////////////////////////

class Obj {
	constructor(pn, arg=false)
	{
        this.curl   = false;
        this.ctitle = null;
        if(arg == false){
            this.id     = 0;
            this.key	= '';
            this.data   = null;
        } else if(arg instanceof Number){
            this.id     = arg;
            this.key	= '';
            this.data   = null;
            
            // Fetch TODO
        } else if(arg instanceof String){
            this.id     = 0;
            this.key	= arg;
            this.data   = null;

            // Fetch TODO
            
        } else {
            //  Assume it's a data structure
            this.id     = arg.id;
            this.key    = arg.key;
            this.data   = arg;
        }
	}
    
    card(here) {
        var table   = document.createElement("table");
        here.appendChild(table);
        var tr      = document.createElement("tr");
        table.appendChild(tr);
        var cname   = document.createElement("td");
        tr.appendChild(cname);
        var name    = cname
                        .appendChild(document.createElement("b"))
                        .appendChild(document.createElement('div'));
        name.setAttribute('id', `name${this.id}`);
        
        var u = this.url();
        if(u != false){
            name    = name.appendChild(document.createElement("a"));
            name.setAttribute('href', u);
        }
        
        name.innerText  = this.title();
        
        var ico = this.icon();
        
        if(ico != 0){
            var cicon   = document.createElement("td");
            cicon.setAttribute("rowspan", "3");
            cicon.setAttribute("width", "70");
            cicon.setAttribute("align", "center");
            tr.appendChild(cicon);
            thumbnail(cicon, ico);
        }
        
        tr      = document.createElement("tr");
        table.appendChild(tr);
        table.setAttribute('border', '1');
        table.setAttribute('width', '100%');
        
		var key			= tr.appendChild(document.createElement("pre"))
						 .appendChild(document.createElement("div"));
		key.setAttribute('id', `key${this.id}`);
		key.innerText   = this.key;
        
		var brief 		= tr .appendChild(document.createElement("small"))
							 .appendChild(document.createElement("i"))
							 .appendChild(document.createElement("div"));
		brief.setAttribute('id', `brief${this.id}`);
		brief.innerText	= this.brief();
    }
    
    icon(){
        return 0;
    }
    
    name() {
        if(this.cname != null)
            return this.cname;
        else 
            return this.key;
    }
    
    pagetitle()
    {
        if(this.cpage != null)
            return this.cpage;
        else 
            return this.title();
    }
    
    title(){
        if(this.ctitle != null)
            return this.ctitle;
        else 
            return this.name();
    }
    
    brief(){
        return "";
    }
    
    url(){
        return this.curl;
    }
};


function emptyLambda() {
}

////////////////////////////////////////////////////////////////////////////////


function vertFirstCardTable(table, items, cols=3){
    const rcnt	= Math.trunc((items.length + cols - 1)/cols);
    for(var r=0;r<rcnt;++r){
        var trow	= document.createElement('tr');
        table.appendChild(trow);
        for(var c=0;c<cols;++c){
            var idx	= r+c*rcnt;
            if(idx >= items.length)
                continue;
            var tdata   = document.createElement('td');
            trow.append(tdata);
            items[idx].card(tdata);
        }
    }
}

function wrapHorzCardTable(table, items, cols=3){
    const rcnt	= Math.trunc((items.length + cols - 1)/cols);
    for(var r=0;r<rcnt;++r){
        var trow	= document.createElement('tr');
        table.appendChild(trow);
        for(var c=0;c<cols;++c){
            var idx	= c+r*cols;
            if(idx >= items.length)
                continue;
            var tdata   = document.createElement('td');
            trow.append(tdata);
            items[idx].card(tdata);
        }
    }
}

function nonnull(items){
    for( const i of items){
		if(i != null)
			return i;
	}
	return null;
}


    class ToggledVisibility {
        constructor (spnID, divID, onoff=0, onShow=null, onFirstShow=null, onHide=null){
            this.onShow = onShow;
            this.onFirstShow    = onFirstShow;
            this.onHide = onHide;
            this.span = document.getElementById(spnID);
            if(this.span == null)
                return;
            this.div = document.getElementById(divID);
            if(this.div == null)
                return;

            //this.
            this.closedIcon = document.createElement("img");
            this.closedIcon.setAttribute("src", "/img/right.svg");
            this.closedIcon.setAttribute("class", "button");
            this.closedIcon.setAttribute("alt", "closed");

            this.openIcon = document.createElement("img");
            this.openIcon.setAttribute("src", "/img/down.svg");
            this.openIcon.setAttribute("class", "button");
            this.openIcon.setAttribute("alt", "open");

            this.span.prepend(this.closedIcon);
            this.span.prepend(this.openIcon);
            this.ssKey  = spnID + "Toggle";
        
            if(sessionStorage.getItem(this.ssKey))
                onoff   = parseInt(sessionStorage.getItem(this.ssKey));
                
            if(onoff){
                this.open();
            } else {
                this.close();
            }
        
            this.closedIcon.addEventListener("click", () => {
                this.open();
            });
            
            this.openIcon.addEventListener("click", () => {
                this.close();
            });

        }
        
        open()
        {
            this.closedIcon.style.display  = "none";
            this.openIcon.style.display    = "inline";
            this.div.style.display         = "block";
            sessionStorage.setItem(this.ssKey, 1);
            if(this.onFirstShow != null){
                this.onFirstShow();
                this.onFirstShow    = null;
            }
            if(this.onShow != null){
                this.onShow();
            }
        }
        
        close()
        {
            this.closedIcon.style.display  = "inline";
            this.openIcon.style.display    = "none";
            this.div.style.display         = "none";
            sessionStorage.setItem(this.ssKey, 0);
            if(this.onHide != null){
                this.onHide();
            }
        }
    };
    
function isString(val) {
  return typeof val === 'string' || val instanceof String;
}
    
function headerSpan(div, spnID, title) {
    let ad = div;
    if(isString(div))
        ad = document.getElementById(div);
    if(ad == null)
        return ;
        
    let spn  = document.createElement("span");
    spn.setAttribute("id", spnID);
    spn.style.display   = "inline";
    ad.appendChild(spn);
        
    let h2  = document.createElement("H2");
    h2.innerText    = title;
    h2.style.display    = "inline";
    ad.appendChild(h2);
            
}
    
    

function clickGraph(divID, title, graphID, onoff=0){
    if(divID == null)
        return;
    
    let div = document.getElementById(divID);
    if(div == null){
        console.log("Bad element!");
        return;
    }
    let spnID   = divID + "Span";

    headerSpan(div, spnID, title);
    
    let miniID  = divID + "Div";
    let miniDiv = document.createElement("div");
    miniDiv.setAttribute("id", miniID);
    div.appendChild(miniDiv);
   
    new ToggledVisibility(spnID, miniID, onoff);
    if(graphID == 0){
        miniDiv.innerText   = "(no graph specified)";
        return;
    } else {
        
        let mapID   = "map" + graphID;
        
        let img = document.createElement("img");
        img.setAttribute("src", pathRewrite(window.location, "/graphviz/svg", "id=" + graphID));
        img.setAttribute("alt", title);
        
        miniDiv.appendChild(img);
        let mapdiv=document.createElement("div");
        miniDiv.appendChild(mapdiv);
        
        fetch(pathRewrite(window.location, "/api/graphviz", "id=" + graphID))
                .then((response) => response.json())
                .then((data) =>  {
            
            img.setAttribute("usemap", "#" + data.name);
            
            mapdiv.innerHTML    = data.html;
        });
    }
}

function keyValue(table, key, value=null, id=null) {
    let tr = document.createElement('tr');
    let th = document.createElement('th');
    th.setAttribute('align', 'left');
    th.innerText = key;
    tr.appendChild(th);
    let td = document.createElement('td');
    if(id != null)
        td.setAttribute("id", id);
    
    if(value != null)
        td.innerText = value;
    tr.appendChild(td);
    table.appendChild(tr);
    return td;
}
