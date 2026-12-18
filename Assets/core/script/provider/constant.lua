local params = {...}

local constant = params.Constant    -- Default parameter


local provider = {}

function provider:begin()
    self.result = constant
end

function provider:finished()
    return self.result ~= nil
end

function provider:get()
    return self.result
end

return provider