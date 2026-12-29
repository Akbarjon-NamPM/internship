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

const string model = "openai/gpt-oss-20b";

size_t write_cb(char* p, size_t sz, size_t n, void* out){
    ((string*)out) -> append(p, sz * n);
    return sz * n;
}

json call_api(const json& body){
    const char* key = getenv("GROQ_API_KEY");
    if(!key){
        throw runtime_error("GROQ_API_KEY is not set");
    }
    CURL* curl = curl_easy_init();
    curl_slist* h = nullptr;
    h = curl_slist_append(h, ("Authorization: Bearer " + string(key)).c_str());
    h = curl_slist_append(h, "content-type: application/json");
    string data = body.dump(), res;
    curl_easy_setopt(curl, CURLOPT_URL, "https://api.groq.com/openai/v1/chat/completions");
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
    json fn = {{"name", "get_price"}, {"description", "Look up the price of a product in the local catalog."}, {"parameters", schema}};
    json tools = json::array({{{"type", "function"}, {"function", fn}}});
    json msgs = json::array({{{"role", "user"}, {"content", q}}});
    while(true){
        json res = call_api({{"model", model}, {"tools", tools}, {"messages", msgs}});
        json msg = res["choices"][0]["message"];
        if(!msg.contains("tool_calls") || msg["tool_calls"].empty()){
            cout << msg["content"].get<string>() << '\n';
            break;
        }
        msgs.pb({{"role", "assistant"}, {"tool_calls", msg["tool_calls"]}});
        for(auto& c : msg["tool_calls"]){
            json args = json::parse(c["function"]["arguments"].get<string>());
            string out = get_price(args["product"].get<string>());
            cout << "[tool] get_price" << args.dump() << " -> " << out << '\n';
            msgs.pb({{"role", "tool"}, {"tool_call_id", c["id"]}, {"content", out}});
        }
    }
}

signed  main(){
    ios_base::sync_with_stdio(false); cin.tie(nullptr);

    int tc = 1;
    //cin >> tc;
    while(tc--) {solve(); }
}
