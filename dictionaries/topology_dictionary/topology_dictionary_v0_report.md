# Topology Dictionary v0

Terrain/topology vocabulary that connects tactical affordance requirements to visible terrain shape contracts.

```text
AI affordance graph -> topology requirements -> terrain/site recipes -> building placement -> Blender proof
```

## Term Counts

| Category | Count |
| --- | ---: |
| `affordance_output` | 3 |
| `site_type` | 1 |
| `terrain_operation` | 2 |
| `topology_feature` | 8 |

Total terms: `14`

## Site Recipes

| Site | Terrain | Foundation | Routes | Affordances |
| --- | ---: | ---: | ---: | ---: |
| `cliff_ledge_tollhouse_site_v0` | 5 | 3 | 2 | 4 |

## Rule

Topology is not decoration. Every site recipe must emit traversal, visibility, or combat affordance facts that later systems can consume.
