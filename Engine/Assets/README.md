# Asset System

Phase 2 adds a deliberately small asset layer:

- stable UUID handles derived from asset-relative paths
- filesystem scan of the active asset root
- cached OBJ mesh loading
- cached texture loading
- editor-facing metadata for the content browser and inspector

Future work:

- persistent asset database
- Assimp-backed import for more formats
- import settings and reimport flow
