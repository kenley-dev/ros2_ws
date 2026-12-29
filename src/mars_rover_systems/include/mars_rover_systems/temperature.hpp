#ifndef MARS_ROVER_SYSTEMS__TEMPERATURE_HPP_
#define MARS_ROVER_SYSTEMS__TEMPERATURE_HPP_

#include <random>
#include <string>

namespace mars_rover_systems
{

// Core temperature logic. Knows nothing about ROS.
class Temperature
{
public:
  Temperature();

  // Returns a simulated temperature: a random number from 20 to 100.
  double read();

  // True if the temperature is above 70 degrees and needs a warning.
  bool is_hot(double temperature) const;

  // Builds the text to log for the given temperature.
  std::string make_message(double temperature) const;

private:
  // The order matters: random_device_ must exist before it seeds generator_.
  std::random_device random_device_;
  std::mt19937 generator_;
  std::uniform_real_distribution<double> distribution_;
};

}  // namespace mars_rover_systems

#endif  // MARS_ROVER_SYSTEMS__TEMPERATURE_HPP_
