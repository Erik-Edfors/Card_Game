local lib = {}

lib.userdata = {}

lib.getdata = function(card)
    return lib.userdata[card]
end

local on_card_created = function(event)
    lib.userdata[event.card] = { }
end

local on_card_removed = function(event)
    lib.userdata[event.card] = nil
end

cardgame.addevent("EVENT_CARD_CREATED", on_card_created)
cardgame.addevent("EVENT_CARD_REMOVED", on_card_removed)

return lib