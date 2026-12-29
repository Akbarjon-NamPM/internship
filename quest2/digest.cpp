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

const vector<string> feeds = {
    "https://techcrunch.com/feed/",
    "https://www.theverge.com/rss/index.xml",
    "https://feeds.arstechnica.com/arstechnica/index",
    "https://www.wired.com/feed/rss",
    "https://www.engadget.com/rss.xml"
};

size_t write_cb(char* p, size_t sz, size_t n, void* out){
    ((string*)out) -> append(p, sz * n);
    return sz * n;
}

string request(const string& url, const string& body = "", const string& key = ""){
    CURL* curl = curl_easy_init();
    curl_slist* h = nullptr;
    string res;
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "trends-digest/1.0");
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 60L);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_cb);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &res);
    if(!body.empty()){
        h = curl_slist_append(h, ("Authorization: Bearer " + key).c_str());
        h = curl_slist_append(h, "Content-Type: application/json");
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, h);
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, body.c_str());
    }
    CURLcode code = curl_easy_perform(curl);
    curl_slist_free_all(h);
    curl_easy_cleanup(curl);
    if(code != CURLE_OK){
        throw runtime_error(curl_easy_strerror(code));
    }
    return res;
}

string clean(string s){
    const vector<pair<string, string>> reps = {{"<![CDATA[", ""}, {"]]>", ""}, {"&#8217;", "'"}, {"&#8216;", "'"}, {"&#8220;", "\""}, {"&#8221;", "\""}, {"&#039;", "'"}, {"&#39;", "'"}, {"&quot;", "\""}, {"&amp;", "&"}};
    for(auto& r : reps){
        size_t p = 0;
        while((p = s.find(r.fi, p)) != string::npos){
            s.replace(p, r.fi.size(), r.se);
            p += r.se.size();
        }
    }
    size_t l = s.find_first_not_of(" \n\r\t"), r = s.find_last_not_of(" \n\r\t");
    return l == string::npos ? "" : s.substr(l, r - l + 1);
}

vector<pair<string, string>> parse(const string& xml){
    vector<pair<string, string>> items;
    regex start("<(item|entry)[ >]"), title("<title[^>]*>([^]*?)</title>"), rss("<link>([^<]+)</link>"), atom("<link[^>]*href=\"([^\"]+)\"");
    sregex_iterator it(all(xml), start), end;
    while(it != end && items.size() < 4){
        size_t l = it -> position();
        ++it;
        size_t r = it == end ? xml.size() : it -> position();
        string block = xml.substr(l, min(r - l, (size_t)3000));
        smatch t, u;
        if(regex_search(block, t, title) && (regex_search(block, u, rss) || regex_search(block, u, atom))){
            items.pb({clean(t[1]), clean(u[1])});
        }
    }
    return items;
}

void solve(){
    const char* key = getenv("GROQ_API_KEY");
    if(!key){
        cout << "GROQ_API_KEY is not set" << '\n';
        exit(1);
    }
    vector<pair<string, string>> items;
    string list;
    for(auto& url : feeds){
        try{
            auto cur = parse(request(url));
            cout << url << ": " << cur.size() << " items" << '\n';
            for(auto& x : cur){
                list += to_string(items.size()) + ". " + x.fi + '\n';
                items.pb(x);
            }
        }
        catch(exception& e){
            cout << url << " failed: " << e.what() << '\n';
        }
    }
    if(items.size() < 5){
        cout << "Not enough news items" << '\n';
        exit(1);
    }
    string prompt = "These are today's tech headlines, numbered. Pick the 5 most important different stories. Reply in JSON: {\"bullets\":[{\"id\":number,\"summary\":\"one sentence based only on the headline\",\"idea\":\"a post idea for a tech brand\"}]}\n\n" + list;
    json body = {{"model", model}, {"response_format", {{"type", "json_object"}}}, {"messages", {{{"role", "user"}, {"content", prompt}}}}};
    json res = json::parse(request("https://api.groq.com/openai/v1/chat/completions", body.dump(-1, ' ', false, json::error_handler_t::replace), key));
    if(res.contains("error")){
        cout << res["error"].dump() << '\n';
        exit(1);
    }
    json out = json::parse(res["choices"][0]["message"]["content"].get<string>());
    time_t now = time(nullptr);
    char date[11];
    strftime(date, sizeof(date), "%Y-%m-%d", gmtime(&now));
    string md = "# Tech trends digest, " + string(date) + "\n\n";
    int cnt = 0;
    for(auto& b : out["bullets"]){
        int id = b["id"].get<int>();
        if(id < 0 || id >= (int)items.size() || cnt == 5){
            continue;
        }
        md += "- **" + items[id].fi + "**: " + b["summary"].get<string>() + " [Source](" + items[id].se + ")\n  - Post idea: " + b["idea"].get<string>() + '\n';
        cnt ++;
    }
    if(cnt != 5){
        cout << "Model returned fewer than 5 valid bullets, run again" << '\n';
        exit(1);
    }
    ofstream("digest.md") << md;
    cout << '\n' << md;
}

signed  main(){
    ios_base::sync_with_stdio(false); cin.tie(nullptr);

    int tc = 1;
    //cin >> tc;
    while(tc--) {solve(); }
}
