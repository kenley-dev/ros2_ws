#ifndef MARS_ROVER_SYSTEMS__HEARTBEAT_HPP_
#define MARS_ROVER_SYSTEMS__HEARTBEAT_HPP_

#include <cstdint>
#include <string>

namespace mars_rover_systems
{

// Core heartbeat logic. Knows nothing about ROS.
class Heartbeat
{
public:
  explicit Heartbeat(const std::string & rover_name);

  // Builds the "I am alive" text for the given time.
  std::string make_message(std::int64_t time_nanoseconds) const;

private:
  std::string rover_name_;
};

}  // namespace mars_rover_systems

#endif  // MARS_ROVER_SYSTEMS__HEARTBEAT_HPP_
