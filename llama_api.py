#!/usr/bin/env python3
import sys
from llama_cpp import Llama

def main():
    if len(sys.argv) < 2:
        print("Error: No prompt provided")
        return

    prompt = sys.argv[1]
    model_path = "/home/wsluser/llm_agent_engine/models/qwen2.5-0.5b-instruct-q4_0.gguf"

    try:
        llm = Llama(model_path=model_path, n_ctx=2048, n_threads=4, verbose=False)
        output = llm(prompt, max_tokens=50, temperature=0.7, echo=False)
        print(output["choices"][0]["text"])
    except Exception as e:
        print(f"Error: {e}")

if __name__ == "__main__":
    main()
