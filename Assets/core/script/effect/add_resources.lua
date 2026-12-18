local params = {...}

local player = params.Player
local source = params.Source
local amount = params.Amount


local effect = {}

function effect:do()
    cardgame.addplayerresources(player, source, amount)
end

return effect