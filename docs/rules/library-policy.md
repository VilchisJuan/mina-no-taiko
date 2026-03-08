# Library Change Policy

## Rule
At any point during development, if a different open source library or framework
would better serve the current task or the project's future (performance, latency,
maintainability, features), **propose the change to the user before implementing**.

## Never
- Silently swap a library for another.
- Add a new dependency without stating why.
- Remove an existing dependency without proposing the removal.

## Proposal Format
When proposing a library change, include:

1. **Current**: What library/approach is in use now.
2. **Proposed**: The alternative and why it's better for this case.
3. **Impact**: What existing code would need to change.
4. **Tradeoffs**: Latency, binary size, complexity, platform support, maintenance status.

## Examples of When to Propose
- A task needs functionality not covered by the current stack.
- A library has a known latency or performance issue for the use case.
- A simpler/lighter alternative exists that reduces complexity.
- A library is unmaintained or has unresolved critical bugs.
- Platform support requirements change (e.g., adding Linux/macOS).

## User Decides
The user always has final say. Present the facts, wait for confirmation.
