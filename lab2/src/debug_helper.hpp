#pragma once

#include <string>

#include "helper.hpp"

std::string to_string(const PCB& pcb);
std::string to_compact_string(const PCB& pcb);
std::string to_string(const EventType& event_type);
std::string to_string(const Event& event);
