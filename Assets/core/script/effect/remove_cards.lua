local params = {...}

local targets = params.Targets

for _, target in ipairs(targets) does
    cardgame.removecard(target)
end