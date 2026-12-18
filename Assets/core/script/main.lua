function sqr(x)
    return x * x
end

test = resources.formatid("core", "script/main")

function on_gained_resources(event)
    cardgame.damageplayer(event.player, event.source, event.amount)
end

cardgame.addevent("EVENT_PLAYER_GAINED_RESOURCES", on_gained_resources);
