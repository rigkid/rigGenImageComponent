# rigGenImageComponent

Data-only image-generation request PODs. Speaks `rig.genimage.request`.

| Type | Schema | Role |
|------|--------|------|
| `CGenImageJob` | `rig.genimage.request` | Authored async tile / image job (mode, prompt, size, strength, trigger, cooldown, source/target) |

No backends, threads, or PNG buffers. This pack files the `.rig` codec (Colorspace-style). The **rigGenImage** trunk runs jobs via `IGenImageBackend`.

[API/docs](https://rigkid.github.io/rigGenImageComponent/)
