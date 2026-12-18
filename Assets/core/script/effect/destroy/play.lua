local Card = include("core:card")
local Target_Cards = include("core:task/target_cards")

local params = {...}

local card_data = Card.getdata(params.card)

local task = Target_Cards.new("Choose Target Card to Destroy", cardgame.getowner(params.card), 1, 1)
local is_valid_target_base = task.is_valid_target
function task:is_valid_target(target)
    return is_valid_target_base(self, target) and target ~= params.card
end

card_data.target_task = task

function on_task_finished(task)
    for _, target in ipairs(task.targets) do
        local discard = cardgame.get_discard(cardgame.get_owner(target))
        cardgame.move_card(target, discard)
    end

    card_data.target_task = nil
end

card_data.target_task.add_callback(on_task_finished)

cardgame.push_task(card_data.target_task)
