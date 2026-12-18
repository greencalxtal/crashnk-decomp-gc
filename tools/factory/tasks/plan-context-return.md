# Tool task: fix `fac plan-context` returning None

`plan_context()` in `tools/factory/fac` builds `prompt` but never returns it,
so `fac plan-context` prints `None` and `fac plan` passes the string "None" to
the planner. Add `return prompt` at the end of `plan_context`. Verify with
`tools/factory/fac plan-context | head`. Commit only `tools/factory/fac`.
