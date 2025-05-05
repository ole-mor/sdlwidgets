# CoreModel: Time Management

Handles application timing, frame counters, and scheduled events.

| Object/Structure   | Associated Functions/Logic         | Description                                          | Use Case                                                                  |
| :----------------- | :--------------------------------- | :--------------------------------------------------- | :------------------------------------------------------------------------ |
| `Clock`            | `GetTicks()`                       | Provides access to monotonic time elapsed.           | Calculating delta time for updates, animations, physics simulations.      |
|                    | `GetTicksNS()`                     |                                                      | Timing operations, benchmarking.                                          |
|                    | `GetPerformanceCounter()`          |                                                      |                                                                           |
|                    | `GetPerformanceFrequency()`        |                                                      |                                                                           |
| `FrameData`        | `UpdateFrameData()`                | Holds information about the current frame.           | Passing timing information to update logic.                               |
|                    | `GetDeltaTime()`                   | Delta time (seconds), frame number, total time.    | FPS calculation/display.                                                  |
|                    | `GetFrameNumber()`                 |                                                      |                                                                           |
|                    | `GetTotalTime()`                   |                                                      |                                                                           |
| `TimerData`        | `AddTimer(interval, callback, ...)`| Manages application-level timers/scheduled events. | Triggering events after delays, periodic updates (outside main loop).     |
|                    | `RemoveTimer(timerID)`             | Uses SDL's timer functions.                          | Implementing animations, cooldowns, timed game logic.                     |
|                    | `GetTimerRemaining(timerID)`       |                                                      |                                                                           |

**SDL Interface:** Uses `SDL_GetTicks`, `SDL_GetTicksNS`, `SDL_GetPerformanceCounter`, `SDL_GetPerformanceFrequency`, `SDL_AddTimer`, `SDL_AddTimerNS`, `SDL_RemoveTimer`.