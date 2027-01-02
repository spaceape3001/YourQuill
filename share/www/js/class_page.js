const params    = new URLSearchParams(window.location.search);
const ID        = params.get('id');

var lineageTable = null;

fetch(pathRewrite(window.location, "/api/class", "options=count&id=" + ID))
        .then((response) => response.json())
        .then((data) =>  
{
    classHeader(data);
    classLineage(data);
    clickGraph("UseGraph", "Class Use Hierarchy", data.usegraph );
});


function classHeader(data){
    let header = document.getElementById("Header");
    if(header == null)
        return;
    let headerTable   = document.createElement("table");
    header.appendChild(headerTable);
    
    headerTable.replaceChildren();  // clear
    keyValue(headerTable, 'ID', ID);
    keyValue(headerTable, 'Key', data.key);
    keyValue(headerTable, 'Name', data.name);
    keyValue(headerTable, 'Brief', data.brief);
    
    let acnt = keyValue(headerTable, "Atoms");
    let a    = document.createElement("a");
    a.setAttribute("href", "/atoms?class=" + data.key);
    acnt.appendChild(a);
    a.appendChild(document.createTextNode(data.count));
}

function classLineage(data){
    let lineage = document.getElementById("Lineage");
    if(lineage == null)
        return;
    headerSpan(lineage, "LineageSpan", "Class Lineage");
        
    let ad2 = document.createElement("div");
    ad2.setAttribute("id", "LineageDiv");
    lineage.appendChild(ad2);
    
    new ToggledVisibility("LineageSpan", "LineageDiv", 1);
    
    let lineageTable   = document.createElement("table");
    ad2.appendChild(lineageTable);
    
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


