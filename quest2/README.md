# Daily tech trends digest agent

Reads 5 tech RSS feeds (TechCrunch, The Verge, Ars Technica, Wired, Engadget), asks an AI model to pick 5 stories, and writes `digest.md` with source links and post ideas.

## How it works
1. Download the 5 feeds and take the 4 newest items from each.
2. Send the numbered headlines to the model (Groq, free plan).
3. The model returns 5 item numbers with a summary and a post idea.
4. The program attaches the real links from the feeds, so the model cannot invent URLs.

## Run
    export GROQ_API_KEY="your-key"
    g++ -std=c++17 digest.cpp -o digest -lcurl
    ./digest

GitHub Actions (`../.github/workflows/digest.yml`) also runs it daily at 03:00 UTC (08:00 Tashkent).
