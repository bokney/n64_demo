#include "shrine.h"
#include <libdragon.h>
#include <t3d/t3d.h>
#include <t3d/t3dmodel.h>
#include "game.h"
#include "ecs/ecs.h"
#include "systems/input.h"
#include "systems/lighting_components.h"
#include "systems/render_components.h"
#include "systems/transform_components.h"
static entity_t camera_entity = MAX_ENTITIES, prism_entity = MAX_ENTITIES, lighting_entity = MAX_ENTITIES;
void shrine_init(void) {
    camera_entity = ecs_create_entity();
    ecs_add_position(camera_entity, (Position){0, 12, 25});
    ecs_add_camera(camera_entity, (Camera){.forward={{0, -.447f, -.894f}}, .up={{0,1,0}}, .fov=T3D_DEG_TO_RAD(60), .near=10, .far=150, .is_active=true});
    prism_entity = ecs_create_entity();
    ecs_add_position(prism_entity, (Position){0, 0, 0});
    ecs_add_rotation(prism_entity, (Rotation){0, 0, 0});
    ecs_add_scale(prism_entity, (Scale){.1f, .1f, .1f});
    T3DModel *model = t3d_model_load("rom:/models/colourful_cube.t3dm");
    if (model) ecs_add_mesh(prism_entity, (Mesh){.model=model});
    lighting_entity = ecs_create_entity();
    fm_vec3_t direction={{-1,1,1}}; fm_vec3_norm(&direction, &direction);
    ecs_add_lighting(lighting_entity, (Lighting){.ambient={80,80,100,255}, .direction_color={238,170,170,255}, .direction=direction, .is_active=true});
}
uint8_t shrine_update(void) { Rotation *r=ecs_get_rotation(prism_entity); if(r) r->yaw += .03f; if(input_action_pressed(ACTION_CONFIRM)) return STATE_COMPLETE; if(input_action_pressed(ACTION_CANCEL)) return STATE_TITLE; return STATE_NONE; }
uint8_t shrine_exit(void) { Mesh *m=ecs_get_mesh(prism_entity); if(m && m->model) t3d_model_free(m->model); ecs_destroy_entity(&prism_entity); ecs_destroy_entity(&camera_entity); ecs_destroy_entity(&lighting_entity); return STATE_NONE; }
void shrine_render(void) { rdpq_set_mode_standard(); rdpq_text_printf(NULL,FONT_BUILTIN_DEBUG_MONO,10,12,"PRISM SHRINE"); rdpq_text_printf(NULL,FONT_BUILTIN_DEBUG_MONO,10,218,"A  AWAKEN THE PRISM"); rdpq_text_printf(NULL,FONT_BUILTIN_DEBUG_MONO,226,218,"B  RETURN"); }
