local Node_Def = include("core:ScriptGraph/node_def")

local node_def = Node_Def.new("TEST_NODE")

local flow_in = node_def.addpin("In", "FLOW_INPUT_PIN")
local flow_out = node_def.addpin("Out", "FLOW_OUTPUT_PIN")

local text_in = node_def.addpin("Text", "VALUE_INPUT_PIN_STRING")
local result_out = node_def.addpin("Result", "VALUE_OUTPUT_PIN_STRING")

flowIn:SetCallback(
    function(node)
        local succeeded, text = node.pins["Text"]:Evaluate();
        if succeeded then
            node.pins["Result"]:Set(text .. " Bing Bong.")
            node.pins["Out"]:Invoke()
        end
    end
)

return node