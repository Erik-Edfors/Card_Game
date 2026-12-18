local Card = include("core:card")

local params = {...}

local card = params.Card    -- Default parameter
local key = params.Key

local provider = {}
provider.finished = false

function provider:begin()
    self.result = Card.getdata(card)[key]
    self.finished = true
end

function provider:finished()
    return self.finished
end

function provider:get()
    return self.result
end

return provider