# Workflows vs agents

## The difference
- **Fixed workflow:** the developer decides the steps in advance. AI may handle one step, but it cannot change the order.
- **AI agent:** the model decides which tools to use, in what order, and when to stop.

**Default rule:** start with a workflow. Use an agent only when the steps cannot be known in advance and a mistake is cheap or easy to catch.

| Question | Workflow | Agent |
|---|---|---|
| Steps | Known in advance | Depend on what is found |
| Cost and speed | Predictable | Varies per run |
| Debugging | Easy, each step is visible | Harder, paths differ |
| Flexibility | Low | High |

## Example 1: Invoice processing
Read an invoice, extract the fields, match them to a purchase order, send for approval.

**Recommendation: fixed workflow.** The steps never change and errors cost money. Use AI only to extract the fields, check them with plain rules, and send mismatches to a person.

## Example 2: Daily industry news digest
Read 5 feeds, pick 5 stories, write summaries and post ideas.

**Recommendation: fixed workflow with one AI step.** Fetching and linking are the same every day. The model only chooses and writes. Attaching links in code stops it from inventing URLs.

## Example 3: Researching a new market
A company asks: "Should we sell our product in another country?"

**Recommendation: AI agent with limits.** Each finding changes what to search next, so the steps cannot be fixed. Give it read-only tools, a maximum number of steps and a budget, require sources, and let a person make the decision.

## Summary
| Example | Choice | Main reason |
|---|---|---|
| Invoice processing | Workflow | Errors are costly |
| News digest | Workflow with one AI step | Same steps daily |
| Market research | Agent with limits | Steps unknown in advance |
