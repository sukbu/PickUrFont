// Create a Windows x64 COFF resource from this application's .rc, ids.h, icon and manifest.
// The Windows SDK route in BUILD_AND_RUN.cmd uses Microsoft's RC directly.
(function () {
    var node = typeof process !== "undefined" && process.versions && process.versions.node;
    var fs = node ? require("fs") : null;
    function read(path) {
        if (node) return fs.readFileSync(path, "utf8").replace(/^\uFEFF/, "");
        var stream = new ActiveXObject("ADODB.Stream");
        stream.Type = 2; stream.Charset = "utf-8"; stream.Open(); stream.LoadFromFile(path);
        var content = stream.ReadText(); stream.Close();
        return content.replace(/^\uFEFF/, "");
    }
    function readBinary(path) {
        if (node) return Array.prototype.slice.call(fs.readFileSync(path));
        var stream = new ActiveXObject("ADODB.Stream");
        stream.Type = 1;
        stream.Open();
        try {
            stream.LoadFromFile(path);
            return new VBArray(stream.Read()).toArray();
        } finally {
            stream.Close();
        }
    }
    function hex(byte) { return ("0" + byte.toString(16)).slice(-2); }
    function write(path, bytes) {
        if (node) { fs.writeFileSync(path, Buffer.from(bytes)); return; }
        var parts = [], i;
        for (i = 0; i < bytes.length; i++) parts.push(hex(bytes[i]));
        var xml = new ActiveXObject("Msxml2.DOMDocument.6.0");
        var value = xml.createElement("bytes");
        value.dataType = "bin.hex"; value.text = parts.join("");
        var stream = new ActiveXObject("ADODB.Stream");
        stream.Type = 1; stream.Open(); stream.Write(value.nodeTypedValue);
        stream.SaveToFile(path, 2); stream.Close();
    }
    function u16(a,x) { a.push(x & 255,(x >>> 8) & 255); }
    function u32(a,x) { u16(a,x); u16(a,x >>> 16); }
    function utf16(a,s) { for(var i=0;i<s.length;i++) u16(a,s.charCodeAt(i)); u16(a,0); }
    function align(a) { while(a.length % 4) a.push(0); }
    function trim(s) { return s.replace(/^\s+|\s+$/g,""); }
    var styles = {DS_SETFONT:64,DS_MODALFRAME:128,WS_POPUP:0x80000000,
        WS_CAPTION:0xc00000,WS_SYSMENU:0x80000,WS_MINIMIZEBOX:0x20000,
        WS_TABSTOP:0x10000,WS_VSCROLL:0x200000,ES_MULTILINE:4,ES_AUTOVSCROLL:64,
        ES_READONLY:2048,CBS_DROPDOWNLIST:3,CBS_SORT:256};
    function flags(s) {
        if(!s) return 0;
        var list=s.split("|"),v=0;
        for(var i=0;i<list.length;i++) {
            var key=trim(list[i]);
            if(!styles.hasOwnProperty(key)) throw Error("Unsupported RC style: "+key);
            v|=styles[key];
        }
        return v;
    }
    function required(s,re) {
        var m=re.exec(s);
        if(!m) throw Error("Invalid or missing RC field: "+re);
        return m;
    }
    function dialog(rc, ids) {
        var kinds={LTEXT:[0x82,0],EDITTEXT:[0x81,0x810000],COMBOBOX:[0x85,0],PUSHBUTTON:[0x80,0x10000]};
        var bounds=required(rc,/^\w+\s+DIALOGEX\s+(\d+),\s*(\d+),\s*(\d+),\s*(\d+)\s*$/m);
        var style=flags(required(rc,/^STYLE\s+([^\r\n]+)/m)[1]);
        var font=required(rc,/^FONT\s+(\d+),\s*"([^"]+)"/m);
        var lines=trim(required(rc,/\bBEGIN\s*([\s\S]*?)\s*\bEND\b/)[1]).split(/\r?\n/);
        var a=[],i,j;
        u16(a,1);u16(a,65535);u32(a,0);u32(a,0);u32(a,style);u16(a,lines.length);
        for(i=1;i<5;i++)u16(a,+bounds[i]);
        u16(a,0);u16(a,0);utf16(a,required(rc,/^CAPTION\s+"([^"]*)"/m)[1]);
        u16(a,+font[1]);u16(a,400);a.push(0,1);utf16(a,font[2]);
        for(i=0;i<lines.length;i++) {
            var m=required(trim(lines[i]),/^(\w+)\s+(?:"([^"]*)",\s*)?([\w-]+),\s*(-?\d+),\s*(-?\d+),\s*(\d+),\s*(\d+)(?:,\s*(.*))?$/);
            var kind=kinds[m[1]],id=m[3]==="-1"?0xffffffff:ids[m[3]];
            if(!kind || typeof id==="undefined") throw Error("Unknown RC control: "+lines[i]);
            align(a);u32(a,0);u32(a,0);u32(a,0x50000000|kind[1]|flags(m[8]));
            for(j=4;j<=7;j++)u16(a,+m[j]);
            u32(a,id);u16(a,65535);u16(a,kind[0]);utf16(a,m[2]||"");u16(a,0);
        }
        return a;
    }
    function utf8(s) {
        var bytes=[],v=unescape(encodeURIComponent(s));
        for(var i=0;i<v.length;i++)bytes.push(v.charCodeAt(i));
        return bytes;
    }
    function dir(a,entries) {
        u32(a,0);u32(a,0);u16(a,0);u16(a,0);u16(a,0);u16(a,entries.length);
        for(var i=0;i<entries.length;i++){u32(a,entries[i][0]);u32(a,entries[i][1]);}
    }
    function add(a,data) { for(var i=0;i<data.length;i++)a.push(data[i]); }
    function word(bytes, at) { return bytes[at] + bytes[at + 1] * 256; }
    function dword(bytes, at) { return word(bytes, at) + word(bytes, at + 2) * 65536; }
    function iconResources(bytes) {
        if (bytes.length < 6 || word(bytes, 0) !== 0 || word(bytes, 2) !== 1)
            throw Error("Invalid ICO header");
        var count = word(bytes, 4), firstImage = 6 + count * 16;
        if (!count || firstImage > bytes.length) throw Error("Invalid ICO directory");
        // A group icon stores a numeric RT_ICON identifier in place of each ICO file offset.
        var group = bytes.slice(0, 6), frames = [];
        for (var i = 0; i < count; i++) {
            var entry = 6 + i * 16;
            var size = dword(bytes, entry + 8), start = dword(bytes, entry + 12);
            if (!size || start < firstImage || start + size > bytes.length)
                throw Error("Invalid ICO image at entry " + (i + 1));
            add(group, bytes.slice(entry, entry + 12));
            u16(group, i + 1);
            frames.push([i + 1, bytes.slice(start, start + size)]);
        }
        return {group: group, frames: frames};
    }

    // Each numeric path is type / resource ID / language 0. Directory offsets
    // are section-relative. The linker relocates only the final data RVAs.
    function resourceObject(groups) {
        var b = [], rel = [], leaves = [], i, j;
        function directory(entries) {
            var offset = b.length;
            dir(b, entries);
            return offset;
        }
        function patch32(at, value) {
            for (var k = 0; k < 4; k++) b[at + k] = (value >>> (k * 8)) & 255;
        }
        function reserveDirectory(ids) {
            var entries = [];
            for (var k = 0; k < ids.length; k++) entries.push([ids[k][0], 0]);
            return directory(entries);
        }
        function pointTo(parent, index, offset, isDirectory) {
            patch32(parent + 16 + index * 8 + 4, offset | (isDirectory ? 0x80000000 : 0));
        }
        var root = reserveDirectory(groups);
        for (i = 0; i < groups.length; i++) {
            var items = groups[i][1], typeDir = reserveDirectory(items);
            pointTo(root, i, typeDir, true);
            for (j = 0; j < items.length; j++) {
                var langDir = directory([[0, 0]]);
                pointTo(typeDir, j, langDir, true);
                leaves.push({language: langDir, bytes: items[j][1]});
            }
        }
        for (i = 0; i < leaves.length; i++) {
            var leaf = leaves[i];
            leaf.entry = b.length;
            pointTo(leaf.language, 0, leaf.entry, false);
            u32(rel, leaf.entry); u32(rel, 0); u16(rel, 3); // IMAGE_REL_AMD64_ADDR32NB
            u32(b, 0); u32(b, leaf.bytes.length); u32(b, 0); u32(b, 0);
        }
        for (i = 0; i < leaves.length; i++) {
            patch32(leaves[i].entry, b.length);
            add(b, leaves[i].bytes);
            align(b);
        }
        var a=[];u16(a,0x8664);u16(a,1);u32(a,0);u32(a,60+b.length+rel.length);u32(a,1);u16(a,0);u16(a,0);
        var name=[46,114,115,114,99,0,0,0]; // .rsrc
        add(a,name);u32(a,0);u32(a,0);u32(a,b.length);u32(a,60);u32(a,60+b.length);u32(a,0);
        u16(a,leaves.length);u16(a,0);u32(a,0x40300040);add(a,b);add(a,rel);
        add(a,name);u32(a,0);u16(a,1);u16(a,0);a.push(3,0);u32(a,4);return a;
    }
    try {
        var args=node?process.argv.slice(2):[WScript.Arguments.Item(0),WScript.Arguments.Item(1)];
        var source=args[0]+"/",ids={},rc=read(source+"PickUrFont.rc");
        read(source+"ids.h").replace(/^\s*#define\s+(\w+)\s+(\d+)\s*$/gm,function(_,key,n){ids[key]=+n;return _;});
        var dlg=required(rc,/^(\w+)\s+DIALOGEX\b/m)[1];
        var mf=required(rc,/^(\d+)\s+RT_MANIFEST\s+"([^"]+)"/m);
        if(!ids[dlg])throw Error("Missing dialog identifier "+dlg);
        var icon = required(rc, /^(\w+)\s+ICON\s+"([^"]+)"/m);
        if (!ids[icon[1]]) throw Error("Missing icon identifier " + icon[1]);
        var ico = iconResources(readBinary(source + icon[2]));
        write(args[1], resourceObject([
            [3, ico.frames],
            [5, [[ids[dlg], dialog(rc, ids)]]],
            [14, [[ids[icon[1]], ico.group]]],
            [24, [[+mf[1], utf8(read(source + mf[2]))]]]
        ]));
    } catch(e) {
        if(node){console.error(e.message);process.exitCode=1;}
        else {WScript.StdErr.WriteLine(e.message || e.description);WScript.Quit(1);}
    }
}());
