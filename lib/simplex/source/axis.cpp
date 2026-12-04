#include <axis.h>

std::ostream& operator<<( std::ostream& os, const Axis& axis )
{
  return os << axis.facet();
}
