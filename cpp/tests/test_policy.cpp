#include "ticket_policy.hpp"
#include <cassert>
int main(){
 using namespace tenantdesk;
 Context c{Role::Customer,State::Resolved,true,true,true};
 assert(allowed(c,Action::Read)); assert(allowed(c,Action::Close));
 c.owns_ticket=false; assert(!allowed(c,Action::Read)); assert(!allowed(c,Action::Close));
 c={Role::Agent,State::Open,false,true,true}; assert(allowed(c,Action::Resolve)); assert(!allowed(c,Action::Assign));
 c={Role::Admin,State::Open,false,false,true}; assert(!allowed(c,Action::Assign));
 c.target_is_active_staff=true; assert(allowed(c,Action::Assign));
 c.expected_revision_matches=false; assert(!allowed(c,Action::Resolve));
 c={Role::Customer,State::Closed,true,true,true}; assert(!allowed(c,Action::Comment));
 c={Role::Admin,State::Closed,false,true,true}; assert(allowed(c,Action::Reopen));
}
