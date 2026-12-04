#include <cube_output.h>
#include <sstream>

namespace cli
{
Color::Modifier color( Axis axis )
{
  static constexpr Color::Modifier colors[] = { Color::red,   Color::blue,  Color::yellow, Color::gray,
                                                Color::white, Color::green, Color::light };
  return colors[3 + axis];
}

Color::Modifier color( Spin spin )
{
  return color( spin.what( _Zi ) );
}

std::string colored( Axis axis )
{
  std::ostringstream out;
  out << color( axis ) << axis << Color::off;
  return out.str();
}

std::string colored( Spin spin )
{
  std::ostringstream out;
  out << color( spin ) << spin << Color::off;
  return out.str();
}

void plot( Spin spin )
{
  clog_( color( spin ), FChar, Color::off );
}
} // namespace cli
