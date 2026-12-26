# Fourth Calamity — Art Direction Rules

- **Style:** Realistic AAA science fiction, dark post-apocalyptic, grounded industrial & bio-anomaly contrast.
- **Visual pillars:** Abandoned futuristic cities, industrial ruins, alien vegetation, biomechanical creatures, underground bunkers, atmospheric storms.
- **Naming conventions:** `LV_`, `BP_`, `WBP_`, `DA_`, `IA_`, `IMC_`, `M_`, `MI_`, `SM_`, `SK_`, `T_`, `NS_`.
- **Asset QA gate:** Verify consistent metric scale, collision bounds, PBR material slots, texture resolution budgets, polygon count, LODs/Nanite eligibility, skeleton/animation compatibility, and commercial licensing before integration.
- **Rendering baseline:** DirectX 12 SM6, Nanite, Virtual Shadow Maps, Software Lumen by default (`DefaultEngine.ini`), TSR anti-aliasing. Avoid unoptimized placeholder meshes in final slices.
