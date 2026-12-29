local lib

lib.VALUE_INPUT_PIN_STRING = {
    .evaluate = function(self)
        return scriptgraph.evaluatepin(self.id, "VALUE_INPUT_PIN_STRING")
    end
}
lib.VALUE_INPUT_PIN_CHAR = {
    .evaluate = function(self)
        return scriptgraph.evaluatepin(self.id, "VALUE_INPUT_PIN_CHAR")
    end
}
lib.FLOW_INPUT_PIN = {
    .setcallback = function(self, callback)
        return scriptgraph.setflowcallback(self.id, callback)
    end
}

function lib:new(name, type)
    object = object or {}
    
    setmetatable(object, { .__index = self[type] })
    self.__index = self

    return object
end

return lib