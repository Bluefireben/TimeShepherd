Select Building -> GetPreview
During Hovering
For Constructables: Update Adjacent Road Textures
-> Store Road pointers + old texture, select new texture, pretending we were placed
-> OnMove: Reset old textures
For Roads: Update own Texture as well, depending on adjacent tiles

OnPlacement:
For Buildings: Place Construction Site, storing BuildingData. When Construction Site is finished, Get Building from BuildingFactory, Replace own tiles with BuildingTiles and place Building

For Roads: If BaseRoad (only mark), simply place road. If higher level road, placable on lower level roads. Create Construction Site, BUT the old road is still walkable. When Construction Site is done, replace old road with new road
Make Roads Inherited -> Each Level is built upon the level below -> if built on a lower level road, only require Resource-Difference to that level.
Downgrade Roads?

RoadConstructionSite Collider above Road Collider -> Selection first hits Construction Site, then Road below