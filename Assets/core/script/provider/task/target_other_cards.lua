local params = {...}

local card = params.Card    -- Default parameter
local min = params.Min
local max = params.Max
local mustown = params.MustOwn
local prompt = param.Prompt


local owner = cardgame.getowner(card)

local provider = {}

function provider:begin()

    -- Create new task and push it
    local task = {}
    function task:gettype()
        return "TASK_TARGET_CARDS"
    end
    function task:getauthority()
        return owner
    end
    function task:getdescriptor()
        return prompt
    end
    function task:finished()
        return self.result ~= nil
    end
    function task:getmin()
        return min
    end
    function task:getmax()
        return max
    end
    if mustown then
        function task:validtarget(target)
            return target ~= card && cardgame.getowner(target) == owner
        end
    else
        function task:validtarget(target)
            return target ~= card
        end
    end
    function task:submit(targets)
        self.result = targets
    end
    function task:reset()
        self.result = nil
    end

    self.task = task

    cardgame.pushtask(self.task)

    -- checking for task being finished
    self.on_task_finished = function(event)
        if task.finished() then
            self.result = self.task.targets
            self.task = nil
            cardgame.removeevent(self.on_task_finished)
        end
    end
    cardgame.addevent("EVENT_TASK_FINISHED", self.on_task_finished)

    -- retract task if card is destroyed
    self.on_card_removed = function(event)
        if card == event.card && self.task ~= nil then
            cardgame.retracttask(self.task)
        end
        cardgame.removeevent("EVENT_CARD_REMOVED", self.on_card_removed)
        cardgame.removeevent("EVENT_TASK_FINISHED", self.on_task_finished)
    end
    cardgame.addevent("EVENT_CARD_REMOVED", self.on_card_removed)

end

function provider:finished()
    return self.result ~= nil
end

function provider:get()
    return self.result
end

return provider