# Requirement to Test Matrix

- Window closes via events: `mandatory_runtime::event_loop_does_not_exit_immediately`, `mandatory_runtime::keyboard_shortcut_allows_clean_exit`
- Mouse and keyboard input managed: `mandatory_runtime::keyboard_shortcut_allows_clean_exit`, `projection_and_render::mouse_tile_selection_symbol_is_exported`
- Frame-rate independent animation loop: `mandatory_runtime::event_loop_does_not_exit_immediately`
- 3D projection map rendering: `projection_and_render::projection_symbol_is_exported`
- Map textures: `projection_and_render::textured_tile_renderer_symbol_is_exported`
- Mouse tile selection: `projection_and_render::mouse_tile_selection_symbol_is_exported`
- At least 3 selectable effects (incl. altitude): `toolbar_effects::*`
- Window size boundaries (should): `editor_contracts::window_minimum_size_is_supported`, `editor_contracts::window_below_minimum_is_rejected`
- Save format `.legend` (should/could): `editor_contracts::legend_save_format_is_supported`, `editor_contracts::non_legend_save_extension_is_rejected`
