package;

import haxe.Timer;
import openfl.events.Event;
import openfl.events.IOErrorEvent;
import openfl.events.SecurityErrorEvent;
import openfl.net.URLLoader;
import openfl.net.URLRequest;
import StringTools;

private typedef ReleaseVersion =
{
    var core:Array<Int>;
    var prerelease:Array<String>;
    var key:String;
}

class VersionCheck
{
    public static inline var URL = "https://thomasdarkson.com/pvzplusplus/version.txt";
    public static inline var CHANGELOG_URL = "https://thomasdarkson.com/pvzplusplus/latest_changelog.txt";
    var pending:String;
    var nextPrompt = 0.0;
    var loader:URLLoader;
    var changelogLoader:URLLoader;
    var pendingRelease:String;
    var timeout:Timer;
    var stopped = false;

    public function new(currentVersion:String)
    {
        var current = parseVersion(currentVersion);
        if (current == null) return;
        loader = new URLLoader();
        loader.addEventListener(Event.COMPLETE, function(_:Event)
        {
            if (stopped) return;
            var body = Std.string(loader.data);
            var latest = parseVersion(body);
            if (latest != null && compare(latest, current) > 0)
                loadChangelog(latest.key);
            else
                finishRequest();
        });
        loader.addEventListener(IOErrorEvent.IO_ERROR, function(_:IOErrorEvent) finishRequest());
        loader.addEventListener(SecurityErrorEvent.SECURITY_ERROR, function(_:SecurityErrorEvent) finishRequest());
        timeout = Timer.delay(onTimeout, 10000);
        try loader.load(new URLRequest(URL)) catch (_:Dynamic) finishRequest();
    }

    function loadChangelog(version:String):Void
    {
        pendingRelease = version;
        changelogLoader = new URLLoader();
        changelogLoader.addEventListener(Event.COMPLETE, function(_:Event)
        {
            if (stopped) return;
            var notes = StringTools.trim(Std.string(changelogLoader.data));
            if (notes.length > 1600) notes = notes.substr(0, 1600) + "\n…";
            pending = version + "\n" + notes;
            finishRequest();
        });
        changelogLoader.addEventListener(IOErrorEvent.IO_ERROR, function(_:IOErrorEvent) finishChangelogWithoutNotes());
        changelogLoader.addEventListener(SecurityErrorEvent.SECURITY_ERROR, function(_:SecurityErrorEvent) finishChangelogWithoutNotes());
        try changelogLoader.load(new URLRequest(CHANGELOG_URL)) catch (_:Dynamic) finishChangelogWithoutNotes();
    }

    function finishChangelogWithoutNotes():Void
    {
        if (pendingRelease != null) pending = pendingRelease + "\nRelease notes are unavailable.";
        finishRequest();
    }

    function onTimeout():Void
    {
        if (pendingRelease != null && pending == null) finishChangelogWithoutNotes();
        else finishRequest();
    }

    function finishRequest():Void
    {
        stopped = true;
        if (timeout != null) { timeout.stop(); timeout = null; }
        if (loader != null)
        {
            try loader.close() catch (_:Dynamic) {}
            loader = null;
        }
        if (changelogLoader != null)
        {
            try changelogLoader.close() catch (_:Dynamic) {}
            changelogLoader = null;
        }
    }

    public function update(showWarning:String->String->Bool):Void
    {
        if (pending == null || Timer.stamp() < nextPrompt) return;
        nextPrompt = Timer.stamp() + 1;
        var shown = false;
        var release = pending.split("\n");
        var version = release.shift();
        var notes = release.join("\n");
        try shown = showWarning(version, notes) catch (_:Dynamic) { pending = null; return; }
        if (!shown) return;
        pending = null;
    }

    public function dispose():Void
    {
        pending = null;
        finishRequest();
    }

    static function parseVersion(text:String):ReleaseVersion
    {
        if (text == null || text.length > 256) return null;
        text = StringTools.trim(text);
        if (text.charCodeAt(0) == 0xfeff) text = StringTools.trim(text.substr(1));
        var pattern = ~/^v?(0|[1-9][0-9]*)\.(0|[1-9][0-9]*)\.(0|[1-9][0-9]*)(?:-([0-9A-Za-z-]+(?:\.[0-9A-Za-z-]+)*))?(?:\+([0-9A-Za-z-]+(?:\.[0-9A-Za-z-]+)*))?$/;
        if (!pattern.match(text)) return null;
        var core:Array<Int> = [];
        for (i in 1...4)
        {
            var value = pattern.matched(i);
            if (value.length > 9) return null;
            core.push(Std.parseInt(value));
        }
        var suffix = pattern.matched(4);
        var prerelease = suffix == null ? [] : suffix.split(".");
        for (id in prerelease)
            if (~/^[0-9]+$/.match(id) && id.length > 1 && id.charAt(0) == "0") return null;
        return {core: core, prerelease: prerelease,
            key: core.join(".") + (prerelease.length == 0 ? "" : "-" + prerelease.join("."))};
    }

    static function compare(a:ReleaseVersion, b:ReleaseVersion):Int
    {
        for (i in 0...3)
            if (a.core[i] != b.core[i]) return a.core[i] > b.core[i] ? 1 : -1;
        if (a.prerelease.length == 0 || b.prerelease.length == 0)
            return a.prerelease.length == b.prerelease.length ? 0 : a.prerelease.length == 0 ? 1 : -1;
        for (i in 0...Std.int(Math.min(a.prerelease.length, b.prerelease.length)))
        {
            var x = a.prerelease[i], y = b.prerelease[i];
            if (x == y) continue;
            var nx = ~/^[0-9]+$/.match(x), ny = ~/^[0-9]+$/.match(y);
            if (nx && ny && x.length != y.length) return x.length > y.length ? 1 : -1;
            if (nx != ny) return nx ? -1 : 1;
            return Reflect.compare(x, y);
        }
        return Reflect.compare(a.prerelease.length, b.prerelease.length);
    }
}
