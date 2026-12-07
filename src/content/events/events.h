#pragma once

// The events of the base game (docs/ARCHITECTURE.md 7.5). game.h includes this header in front of
// app/game_state.h, because Registries holds the events registry by value. The update handlers are in
// content/events/events_lcz.cpp, events_hcz.cpp and events_ez.cpp; content/events/register.cpp registers them.
#include <functional>

struct Game;
struct Registries;

// What an update handler tells UpdateEvents. StopAll is the Blitz Exit out of the event loop (the old goto
// bb_exit1): it skips this event's CatchErrors and still runs the explosion tail.
enum class EventFlow {
	Next,
	StopAll,
};

// The former locals of UpdateEvents that the update code uses, zeroed once per call of UpdateEvents as they were:
// a value can flow from one event's update into the next one's (CONVENTIONS.md 4.15).
struct EventScratch {};

// An entry of the events registry; the key is the event name. UpdateEvents calls update for every event of that
// name, every frame.
struct EventType {
	std::function<EventFlow(bbRef<Event> &e, Game &g, EventScratch &s)> update;
};

namespace content {
void registerEventsLcz(Registries &reg); // content/events/events_lcz.cpp
void registerEventsHcz(Registries &reg); // content/events/events_hcz.cpp
void registerEventsEz(Registries &reg); // content/events/events_ez.cpp
} // namespace content
