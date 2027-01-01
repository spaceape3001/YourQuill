const params    = new URLSearchParams(window.location.search);
const ID        = params.get('id');

var lineageTable = null;

var cls = run("/api/class", (data) => {
    return new Class(data);
}, firstLoad);

function firstLoad(cls){
    classHeader(cls);
    classLineage(cls);
    clickGraph("UseGraph", "Class Use Hierarchy", cls.data.usegraph );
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

function classLineage(data){
    if(lineageTable == null){
        lineageTable  = document.getElementById("ClassLineage");
        if(lineageTable == null){
            let ad  = document.getElementById("Lineage");
            if(ad == null)
                return;
            
            headerSpan(ad, "LineageSpan", "Class Lineage");
            
            let ad2 = document.createElement("div");
            ad2.setAttribute("id", "LineageDiv");
            ad.appendChild(ad2);
            
            new ToggledVisibility("LineageSpan", "LineageDiv", 1);
            
            lineageTable   = document.createElement("table");
            lineageTable.setAttribute("id", "ClassLineage");
            ad2.appendChild(lineageTable);
        }
    }
    
    lineageTable.replaceChildren();  // clear
    
    keyValue(lineageTable, 'Base (def)', "(pending)", "ClassBaseDef");
    keyValue(lineageTable, 'Base (all)', "(pending)", "ClassBaseAll");
    keyValue(lineageTable, 'Derive (def)', "(pending)", "ClassDeriveDef");
    keyValue(lineageTable, 'Derive (all)', "(pending)", "ClassDeriveAll");
    keyValue(lineageTable, 'Reverse (def)', "(pending)", "ClassReverseDef");
    keyValue(lineageTable, 'Reverse (all)', "(pending)", "ClassReverseAll");
    keyValue(lineageTable, 'Source (def)', "(pending)", "ClassSourceDef");
    keyValue(lineageTable, 'Source (all)', "(pending)", "ClassSourceAll");
    keyValue(lineageTable, 'Target (def)', "(pending)", "ClassTargetDef");
    keyValue(lineageTable, 'Target (all)', "(pending)", "ClassTargetAll");
    
    classesLine("/api/class/bases/def", "ClassBaseDef");
    classesLine("/api/class/bases/all", "ClassBaseAll");
    classesLine("/api/class/derives/def", "ClassDeriveDef");
    classesLine("/api/class/derives/all", "ClassDeriveAll");
    classesLine("/api/class/reverses/def", "ClassReverseDef");
    classesLine("/api/class/reverses/all", "ClassReverseAll");
    classesLine("/api/class/sources/def", "ClassSourceDef");
    classesLine("/api/class/sources/all", "ClassSourceAll");
    classesLine("/api/class/targets/def", "ClassTargetDef");
    classesLine("/api/class/targets/all", "ClassTargetAll");
}

function classesLine(path, elem){
    fetch(pathRewrite(window.location, path, "id=" + ID))
        .then((response) => response.json())
        .then((data) =>  {
        
        let kv      = document.getElementById(elem);
        let classes = toClasses(data.classes);
        let first   = true;
        
        kv.replaceChildren();
        for(const n in classes){
            if(first){
                first = false;
            } else {
                kv.appendChild(document.createTextNode(", "));
            }
            
            let c = classes[n];
            let a = document.createElement("a");
            a.setAttribute("href", "/class?id=" + c.id);
            a.appendChild(document.createTextNode(c.name()));
            kv.appendChild(a);
        }
    });
}



