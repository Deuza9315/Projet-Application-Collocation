// Qt WebChannel JS client - standalone version
(function(){
"use strict";
var QWebChannelMessageTypes = {
    signal: 1, propertyUpdate: 2, init: 3, idle: 4,
    debug: 5, invokeMethod: 6, connectToSignal: 7,
    disconnectFromSignal: 8, setProperty: 9, response: 10
};
var QWebChannel = function(transport, initCallback) {
    if (typeof transport === "undefined" || !transport) {
        console.error("WebChannel: invalid transport");
        return;
    }
    var channel = this;
    this.transport = transport;
    this.send = function(data) {
        if (typeof data !== "string") data = JSON.stringify(data);
        channel.transport.send(data);
    };
    this.transport.onmessage = function(message) {
        var data = message.data;
        if (typeof data === "string") data = JSON.parse(data);
        switch (data.type) {
            case QWebChannelMessageTypes.signal:        channel.handleSignal(data); break;
            case QWebChannelMessageTypes.response:      channel.handleResponse(data); break;
            case QWebChannelMessageTypes.propertyUpdate:channel.handlePropertyUpdate(data); break;
            default: console.error("invalid message", data); break;
        }
    };
    this.execCallbacks = {};
    this.execId = 0;
    this.exec = function(data, callback) {
        if (!callback) { channel.send(data); return; }
        if (channel.execId === Number.MAX_VALUE) channel.execId = 0;
        data.id = channel.execId++;
        channel.execCallbacks[data.id] = callback;
        channel.send(data);
    };
    this.objects = {};
    this.handleSignal = function(message) {
        var obj = channel.objects[message.object];
        if (obj) obj.signalEmitted(message.signal, message.args);
    };
    this.handleResponse = function(message) {
        if (message.id === undefined) return;
        channel.execCallbacks[message.id](message.data);
        delete channel.execCallbacks[message.id];
    };
    this.handlePropertyUpdate = function(message) {
        for (var i in message.data) {
            var data = message.data[i];
            var obj = channel.objects[data.object];
            if (obj) obj.propertyUpdate(data.signals, data.properties);
        }
        channel.exec({type: QWebChannelMessageTypes.idle});
    };
    this.debug = function(message) { channel.send({type: QWebChannelMessageTypes.debug, data: message}); };
    channel.exec({type: QWebChannelMessageTypes.init}, function(data) {
        for (var objectName in data) {
            var objectInfo = data[objectName];
            channel.objects[objectName] = new QObject(objectName, objectInfo, channel);
        }
        for (var obj in channel.objects) {
            channel.objects[obj].unwrapQObjects(channel.objects[obj]);
        }
        if (initCallback) initCallback(channel);
        channel.exec({type: QWebChannelMessageTypes.idle});
    });
};
function QObject(name, data, webChannel) {
    this.__id__ = name;
    webChannel.objects[name] = this;
    this.signals  = {};
    this.methods  = {};
    this.properties = {};
    this.propertyCache = {};
    var object = this;
    // Signaux
    for (var i in data.signals) {
        var signal = data.signals[i];
        this.signals[signal] = signal;
        (function(sig){
            object[sig] = {
                connect: function(cb){ object.signalCallbacks[sig]=object.signalCallbacks[sig]||[]; object.signalCallbacks[sig].push(cb); },
                disconnect: function(cb){ var cbs=object.signalCallbacks[sig]||[]; var idx=cbs.indexOf(cb); if(idx!==-1)cbs.splice(idx,1); }
            };
        })(signal);
    }
    this.signalCallbacks = {};
    this.signalEmitted = function(signalName, signalArgs) {
        var cbs = object.signalCallbacks[signalName] || [];
        for (var i = 0; i < cbs.length; i++) cbs[i].apply(object, signalArgs);
    };
    // Méthodes
    for (var i in data.methods) {
        var method = data.methods[i];
        this.methods[method] = method;
        (function(m){
            object[m] = function() {
                var args = Array.prototype.slice.call(arguments);
                var callback;
                if (args.length > 0 && typeof args[args.length-1] === 'function') callback = args.pop();
                webChannel.exec({type:QWebChannelMessageTypes.invokeMethod, object:object.__id__, method:m, args:args}, function(response){
                    if (response !== undefined) {
                        var result = webChannel.unwrapQObject(response);
                        if (callback) callback(result);
                    }
                });
            };
        })(method);
    }
    // Propriétés
    for (var i in data.properties) {
        var propertyInfo = data.properties[i];
        var propertyName = propertyInfo[1];
        this.propertyCache[propertyName] = webChannel.unwrapQObject(propertyInfo[2]);
        (function(prop){
            Object.defineProperty(object, prop, {
                configurable: true,
                get: function(){ return object.propertyCache[prop]; },
                set: function(value){
                    object.propertyCache[prop] = value;
                    webChannel.exec({type:QWebChannelMessageTypes.setProperty, object:object.__id__, property:prop, value:value});
                }
            });
        })(propertyName);
    }
    this.propertyUpdate = function(signals, propertyMap) {
        for (var propertyIndex in propertyMap) {
            var propertyValue = propertyMap[propertyIndex];
            this.propertyCache[propertyIndex] = webChannel.unwrapQObject(propertyValue);
        }
        for (var signalIndex in signals) {
            var signal = signals[signalIndex];
            this.signalEmitted(signal, [this.propertyCache]);
        }
    };
    this.unwrapQObjects = function(response) {
        // no-op for simple types
    };
}
// Unwrap
QWebChannel.prototype.unwrapQObject = function(response) { return response; };
window.QWebChannel = QWebChannel;
})();
