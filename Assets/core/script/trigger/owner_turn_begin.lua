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
local function on_turn_begin(event)
    if cardgame.getowner(card) == event.player then
        trigger.triggered = true
    end
end

-- Removing on_turn_begin event when card is destroyed
local function on_card_removed()
    cardgame.removeevent("EVENT_TURN_BEGIN", on_turn_begin)
    cardgame.removeevent("EVENT_CARD_REMOVED", on_card_removed)
end

cardgame.addevent("EVENT_TURN_BEGIN", on_turn_begin)
cardgame.addevent("EVENT_CARD_REMOVED", on_card_removed)

return trigger