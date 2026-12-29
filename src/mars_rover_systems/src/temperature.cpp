#include "mars_rover_systems/temperature.hpp"

#include <string>

namespace mars_rover_systems
{

Temperature::Temperature()
: generator_(random_device_()), distribution_(20.0, 100.0)
{
}

double Temperature::read()
{
  return distribution_(generator_);
}

bool Temperature::is_hot(double temperature) const
{
  return temperature > 70;
}

std::string Temperature::make_message(double temperature) const
{
  const std::string value = std::to_string(temperature);
  if (is_hot(temperature)) {
    return "The temperature is very HOT at " + value + " degrees Celcius";
  }
  return "The temperature is " + value + " degrees Celcius";
}

}  // namespace mars_rover_systems
