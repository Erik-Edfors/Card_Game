local params = {...}

local source = params.Source
local targets = params.Targets
local amount = params.Amount


local effect = {}

function effect:do()
    for _, target in targets do
        cardgame.damageplayer(target, source, amount)
    end
end

return effect