local params = {...}

local card = params.Card    -- Default parameter


local trigger = {}
trigger.triggered = false
function trigger:check()
    if trigger.triggered then
        trigger.triggered = false
        return true
    end
    
    return false
end

-- Checks when card is played
local function on_card_played(event)
    if card == event.card then
        trigger.triggered = true
    end
end

-- Removing on_turn_begin event when card is destroyed
local function on_card_removed()
    cardgame.removeevent("EVENT_CARD_PLAYED", on_card_played)
    cardgame.removeevent("EVENT_CARD_REMOVED", on_card_removed)
end

cardgame.addevent("EVENT_CARD_PLAYED", on_card_played)
cardgame.addevent("EVENT_CARD_REMOVED", on_card_removed)

return trigger