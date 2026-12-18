local params = {...}

local card = params.Card    -- Default parameter


local provider = {}

function provider:begin()
    self.result = card
end

function provider:finished()
    return self.result ~= nil
end

function provider:get()
    return self.result
end

return provider
