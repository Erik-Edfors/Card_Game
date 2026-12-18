local params = {...}

local card = params.Card    -- Default parameter
local owner = cardgame.getowner(card)

local provider = {}

function provider:begin()
    self.result = owner
end

function provider:finished()
    return self.result ~= nil
end

function provider:get()
    return self.result
end

return provider