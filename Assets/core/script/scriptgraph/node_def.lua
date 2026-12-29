local Pin = include("core:scriptgraph/pin")

local lib

function lib:addpin(name, type)
    local pin = Pin.new(type)
    self.pins[name] = pin
    
    return pin
end

function lib:new(object)
    object = object or {}
    
    setmetatable(object, self)
    self.__index = self

    return object
end

return lib