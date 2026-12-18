local tasks = include("core:tasks")

local lib = {}

lib.damage.new = function(damage, targetsTask)
    return {
        .events = {
            ["EVENT_CARD_PLAYED"] = function(effect, event) = {
                if effect.card == event.card then
                    if effect.tasks ~= nil then
                        if effect.tasks.targets ~= nil then
                            cardgame.pushtask(effect.tasks.targets)
                        end
                    end
                end
            },
            ["EVENT_TASK_FINISHED"] = function(effect, event) = {
                if effect.tasks ~= nil then
                    if effect.tasks.targets ~= nil then
                        if effect.tasks.targets.finished then
                            for _, target in ipairs(effect.tasks.targets.targets) do

                            end
                            effect.tasks.targets.reset()
                        end
                    end
                end
            }
        }
    }
end


-- Needed effect information
--
-- effects should have a do function that does the effect
-- effects should be given needed information for the effect
-- effects should give information of what kind of information is needed (for example; targets, amount, options, etc)
-- effects should have name and description formatting (description should account for number of targets, amount, options, etc)
--

lib.Damage.new = function() 
    local effect = {}
    effect:
end

local damage = {}
damage.getname = function(effect)
    return "Damage"
end
damage.getdesc = function(effect)
    return string.format("Deal %i Damage", effect.amount)
end
damage.infoblocks = [
    {
        name = "Amount",
        desc = "The amount of damage to deal",
        identity = "amount",
        type = "INTEGER"
    },
    {
        name = "Targets",
        desc = "The targets to deal damage to",
        identity = "targetstask",
        type = "PLAYER_LIST"
    }
]

damage.do = function(effect)
    for _, player in ipairs(effect.targets) do
        cardgame.damageplayer(player, effect.card, effect.amount)
    end
end

cardgame.registereffect(damage)


return lib