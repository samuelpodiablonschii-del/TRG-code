define inner_task (
    unknown_stack_trace_probe_command
)
define outer_task (
    inner_task
)
outer_task
