local lib = {}

lib.players = {}

lib.getplayeruserdata = function(player)
    return lib.players[player]
end

local on_player_created = function(event)
    lib.players[event.player] = {}
end

local on_player_removed = function(event)
    lib.players[event.player] = nil
end

cardgame.addevent("EVENT_PLAYER_CREATED", on_player_created)
cardgame.addevent("EVENT_PLAYER_REMOVED", on_player_removed)

return lib