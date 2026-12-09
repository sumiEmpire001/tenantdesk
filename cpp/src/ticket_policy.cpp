#include "ticket_policy.hpp"
namespace tenantdesk {
bool allowed(const Context& c, Action a) {
 if(!c.expected_revision_matches) return false;
 switch(a) {
 case Action::Read: return c.role!=Role::Customer || c.owns_ticket;
 case Action::Comment: return (c.role!=Role::Customer || c.owns_ticket) && c.state!=State::Closed;
 case Action::Assign: return c.role==Role::Admin && c.target_is_active_staff && c.state!=State::Closed;
 case Action::Resolve: return (c.role==Role::Agent || c.role==Role::Admin) && (c.state==State::Open || c.state==State::InProgress);
 case Action::Close: return c.role==Role::Customer && c.owns_ticket && c.state==State::Resolved;
 case Action::Reopen: return c.role==Role::Admin && c.state==State::Closed;
 }
 return false;
}
}
