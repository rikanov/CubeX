#include <spin.h>

std::string Spin::str() const
{
  std::string result;
  Perm3 perm( m_id );
  for ( auto orient : { _X.inv(), _Y.inv(), _Z.inv() } )
  {
    result.push_back( perm[orient].facet() );
  }
  result.push_back( '(' );
  if ( m_id < 10 )
    result += ' ';
  result += std::to_string( m_id );
  result.push_back( ')' );
  return result;
}

std::ostream& operator<<( std::ostream& os, const Spin& spin )
{
  return os << spin.str();
}
