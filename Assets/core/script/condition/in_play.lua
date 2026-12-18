local params = {...}

local card = params.Card -- Default parameter

local condition = {}

function condition:check()
    return cardgame.getplay(cardgame.getowner(card)) == cardgame.getlocation(card)
end

return condition