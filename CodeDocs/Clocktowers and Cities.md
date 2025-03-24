Each GridSquare stores it's corresponding City/Clocktower. When a GridSquare is affected by 2 Clocktowers the 2 Cities are merged together => The 2 Cities become 1 City with shared Resources. When they don't overlap anymore, the Cities are split again, and depending on the Buildings' effective Clocktower the Resources are redistributed onto the Cities.

Clocktower:
- Highlight all affected Squares
- Highlight all affected Constructables
- Notify all affected Objects of a change in Speed

IAffectedByTime:
- All objects store cached float values for all affecting SpeedOfTimes, upon event update the cache of ClockTower with corresponding Guid
- Cached float value for total SpeedOfTime, updated whenever any SpeedOfTime is updated