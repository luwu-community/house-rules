# house-rules

The one place for automated prose and code checks. A new prose flag goes in `checks/prose/rules.luwu` with an example, never in a
caller. Run `seal tests/run.luwu` after a change. `checks/` never loads anything from `agent-hooks`, which depends on it.
