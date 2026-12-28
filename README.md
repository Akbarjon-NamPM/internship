# My first tool-using AI

An AI model looks up product prices in a local file by calling a C++ function.

## Run (Ubuntu / WSL)
    sudo apt install g++ libcurl4-openssl-dev nlohmann-json3-dev
    export ANTHROPIC_API_KEY="your-key"
    g++ -std=c++17 agent.cpp -o agent -lcurl
    ./agent

Example question: `How much do a mouse and a keyboard cost together?`

## The tool-use loop
1. **Define the tool.** The script describes `get_price`: its name, purpose and input schema.
2. **Send the question.** The question and tool definition go to the model.
3. **Model requests a tool.** It replies with `stop_reason = "tool_use"`, the tool name and arguments. The model does not run any code itself.
4. **Run the function.** The script calls `get_price`, which reads `products.json`.
5. **Return the result.** The script sends a `tool_result` with the matching `tool_use_id`.
6. **Repeat or finish.** The model either asks for another tool or gives the final answer, which ends the loop.
