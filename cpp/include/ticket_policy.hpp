#pragma once
namespace tenantdesk {
enum class Role { Customer, Agent, Admin };
enum class State { Open, InProgress, Resolved, Closed };
enum class Action { Read, Comment, Assign, Resolve, Close, Reopen };
struct Context { Role role; State state; bool owns_ticket; bool target_is_active_staff; bool expected_revision_matches; };
bool allowed(const Context& c, Action a);
}
