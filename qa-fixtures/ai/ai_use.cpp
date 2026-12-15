// AI usage planted on purpose: see expected-findings.json. Nothing here runs.
#include <curl/curl.h>
#include <onnxruntime_cxx_api.h>
#include <string>
#include "llama.h"

// We compared gpt-4-turbo last year and dropped it (a comment is not usage).
static const char *PRINTER_MODEL = "LaserJet-4000";

llama_model *local_model() {
    return llama_model_load_from_file("models/tiny-qa.gguf", llama_model_default_params());
}

Ort::Session classifier(Ort::Env &env) {
    return Ort::Session(env, "models/classifier.onnx", Ort::SessionOptions{});
}

void chat(CURL *curl) {
    const std::string model = "gpt-4o-mini";
    const std::string body = "{\"model\":\"" + model + "\"}";
    curl_easy_setopt(curl, CURLOPT_URL, "https://api.openai.com/v1/chat/completions");
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, body.c_str());
}

const char *claude_model() { return "claude-sonnet-4-5"; }
