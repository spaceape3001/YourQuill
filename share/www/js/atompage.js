const   params    = new URLSearchParams(window.location.search);
const   ID        = params.get('id');
var     pageData  = null;
var     isCharacter = false;

fetch(pathRewrite(window.location, "/api/atom", "options=classes,attributes,context&id=" + ID))
        .then((response) => response.json())
        .then((data) =>  {
    console.log(data);
    
    for(const n in data.classes){
        if(data.classes[n].key.toLowerCase() == "character")
            isCharacter = true;
    }
    
    setTitle(data);
    doHeader(data);
    doAttributes(data);
    if(isCharacter)
        doFamilyTree(data);
    if(data.leaf)
        doContext(data);
});

function setTitle(data){
    let name    = (data.name != '') ? data.name : data.key;
    document.title  = name + " (Atom)";
    
    let title   = document.getElementById("title");
    if(title == null)
        return;
        
    title.replaceChildren();
    title.appendChild(document.createTextNode(name));
    
    let icon = data.icon;
    if(icon == 0){
        for(const n in data.classes){
            let c = data.classes[n];
            if(c.icon){
                icon    = c.icon;
                break;
            }
        }
    }
    
    if(icon != 0){
        title.appendChild(document.createTextNode(' '));
        let img = document.createElement("img");
        img.setAttribute("class", "icon");
        img.setAttribute("src", "/image?id=" + icon);
        img.setAttribute("alt", "[icon]");
        title.appendChild(img);
    }
}

function classLine(elem, classes){
    let first = true;
    console.log(classes);
    for(const n in classes){
        let c     = classes[n];
        if(first){
            first = false;
        } else {
            elem.appendChild(document.createTextNode(", "));
        }
        
        let k = (c.name != '') ? c.name : c.key;
    
        let a = document.createElement("a");
        a.setAttribute("href", "/class?id=" + c.id);
        elem.appendChild(a);
    
        a.appendChild(document.createTextNode(k));
    }
}

function doHeader(data) {
    const header  = document.getElementById("Header");
    if(header == null)
        return;
        
    const table   = document.createElement("table");
    table.setAttribute("id", "AtomHeader");
    header.appendChild(table);

    keyValue(table, "ID", data.id);
    keyValue(table, "Key", data.key);
    keyValue(table, "Name", data.name);
    keyValue(table, "Brief", data.brief);

    classLine(keyValue(table, "Classes"), data.classes);
}


function doAttributes(data){
    const attributes    = document.getElementById("Attributes");
    if(attributes == null)
        return ;
    
    headerSpan(attributes, "AttributeSpan", "Attributes");

    let adiv    = document.createElement("div");
    adiv.setAttribute("id", "AttributeDiv");
    attributes.appendChild(adiv);

    let attrTable   = document.createElement("table");
    adiv.appendChild(attrTable);

    new ToggledVisibility("AttributeSpan", "AttributeDiv");
    for( const n in data.attributes){
        let attr = data.attributes[n];
        keyValue(attrTable, attr.key, attr.value);
    }
}

function doFamilyTree(data){
    clickGraph("FamilyTree", "Family Tree", 0);
}

function doContext(data){
    let context = document.getElementById("Context");
    if(context == null)
        return;
    headerSpan(context, "ContextSpan", "Context");
    
    let cdiv    = document.createElement("div");
    cdiv.setAttribute("id", "ContextDiv");
    context.appendChild(cdiv);
    
    new ToggledVisibility("ContextSpan", "ContextDiv");
    
    if(data.context.length == 0){
        cdiv.innerText = "(no context available)";
    } else {
        for(const n in data.context){
            const ctx = data.context[n];
            cdiv.innerText += ctx.data;
        }
    }
    
/*

    function writeAtomContext(contextList) {
        ensureAtomContext();
        contextDiv.replaceChildren();
        for(const n in contextList){
            contextDiv.innerText += contextList[n].data;
        }
    }
*/    
}

