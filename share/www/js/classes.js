
class Class extends Obj {
	constructor(arg = false)
	{
		super("/api/class", arg);
	}
    
    icon(){
        return this.data.icon;
    }
    
    name() {
		if(this.data.name != ''){
			return this.data.name;
		} else {
			return this.key;
		}
    }

    pagetitle(){
        return this.name() + " (Class)";
    }
    
    brief(){
        return this.data.brief;
    }

    url(){
        return `/class?id=${this.id}`;
    }
};

function toClasses(data) {
    var ret = [];
    for( const x of data)
        ret.push(new Class(x));
    return ret;
}

