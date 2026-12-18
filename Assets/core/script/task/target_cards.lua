local lib = {}

function lib.new(prompt, authority, min, max)
    local task = {}
    
    task.prompt = prompt
    task.finished = false
    task.authority = authority
    task.min = min
    task.max = max

    function task:get_type()
        return "TASK_TARGET_CARDS"
    end
    
    function task:get_prompt()
        return self.prompt
    end
    
    function task:get_finished()
        return self.finished
    end
    
    function task:get_authority()
        return self.authority
    end
 
    function task:get_min_targets()
        return self.min
    end
    
    function task:get_max_targets()
        return self.max
    end

    function task:is_valid_target(target)
        return cardgame.is_card(target)
    end

    function task:submit(targets)

        if self.get_finished() then
            return false
        end

        for _, target in ipairs(targets) do
            if not self.is_valid_target(target) then
                return false
            end
        end

        task.targets = targets
        task.finished = true
    end
end

return lib