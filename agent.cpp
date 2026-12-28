#pragma GCC optimize("O3")
#pragma GCC optimize("unroll-loops")

#include <bits/stdc++.h>
#include <curl/curl.h>
#include <nlohmann/json.hpp>
using namespace std;
using json = nlohmann::json;

#define all(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second

typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;

const ll inf = 1e18, mod = 1e9 + 7, mxn = 1e5 + 5;

const string model = "claude-haiku-5-5";

size_t write_cb(char* p, size_t sz, size_t n, void* out){
    ((string*)out) -> append(p, sz * n);
    return sz * n;
}

json call_api(const json& body){
    const char* key = getenv("ANTHROPIC_API_KEY");
    if(!key){
        throw runtime_error("ANTHROPIC_API_KEY is not set");
    }
    CURL* curl = curl_easy_init();
    curl_slist* h = nullptr;
    h = curl_slist_append(h, ("x-api-key: " + string(key)).c_str());
    h = curl_slist_append(h, "anthropic-version: 2023-06-01");
    h = curl_slist_append(h, "content-type: application/json");
    string data = body.dump(), res;
    curl_easy_setopt(curl, CURLOPT_URL, "https://api.anthropic.com/v1/messages");
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, h);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, data.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_cb);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &res);
    CURLcode code = curl_easy_perform(curl);
    curl_slist_free_all(h);
    curl_easy_cleanup(curl);
    if(code != CURLE_OK){
        throw runtime_error(curl_easy_strerror(code));
    }
    json out = json::parse(res);
    if(out.contains("error")){
        throw runtime_error(out["error"].dump());
    }
    return out;
}

string get_price(string name){
    ifstream f("products.json");
    if(!f){
        return "Price file not found";
    }
    json prices = json::parse(f);
    for(char& c : name){
        c = tolower(c);
    }
    if(!prices.contains(name)){
        return "Product '" + name + "' not found";
    }
    return prices[name].dump() + " USD";
}

void solve(){
    string q;
    cout << "Ask: " << flush;
    getline(cin, q);
    json schema = {{"type", "object"}, {"properties", {{"product", {{"type", "string"}}}}}, {"required", {"product"}}};
    json tools = json::array({{{"name", "get_price"}, {"description", "Look up the price of a product in the local catalog."}, {"input_schema", schema}}});
    json msgs = json::array({{{"role", "user"}, {"content", q}}});
    while(true){
        json res = call_api({{"model", model}, {"max_tokens", 1024}, {"tools", tools}, {"messages", msgs}});
        msgs.pb({{"role", "assistant"}, {"content", res["content"]}});
        if(res["stop_reason"] != "tool_use"){
            for(auto& b : res["content"]){
                if(b["type"] == "text"){
                    cout << b["text"].get<string>();
                }
            }
            cout << '\n';
            break;
        }
        json results = json::array();
        for(auto& b : res["content"]){
            if(b["type"] == "tool_use"){
                string out = get_price(b["input"]["product"].get<string>());
                cout << "[tool] " << b["name"].get<string>() << b["input"].dump() << " -> " << out << '\n';
                results.pb({{"type", "tool_result"}, {"tool_use_id", b["id"]}, {"content", out}});
            }
        }
        msgs.pb({{"role", "user"}, {"content", results}});
    }
}

signed  main(){
    ios_base::sync_with_stdio(false); cin.tie(nullptr);

    int tc = 1;
    //cin >> tc;
    while(tc--) {solve(); }
}
