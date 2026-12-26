// legoapi/gizflow.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "decomp.h"
#include "legoapi/gizmo/base/gizflow.h"
#include "legoapi/world/world_shared.h"
#include "nu2api/nucore/nustring.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

// FUNCTION: LEGOINDY 0x00627ec0
void GizFlowStoreProgress(GIZFLOW *system, GIZFLOWPROGRESS *progress) {
    FLOWBOX *box;
    i32 i;

    if (system == NULL || progress == NULL) {
        return;
    }

    memset(progress, 0, sizeof(*progress));
    progress->valid = 1;
    box = system->flowboxes;
    for (i = 0; i < system->flowbox_count; ++i, ++box) {
        i32 word = i / 32;
        u32 bit = 1u << (i & 31);
        if (box->enabled) {
            progress->active[word] |= bit;
        }
        if (box->triggered) {
            progress->triggered[word] |= bit;
        }
        if (box->finished) {
            progress->completed[word] |= bit;
        }
        if (box->latched) {
            progress->latched[word] |= bit;
        }
        if (box->output_state) {
            progress->output_state[word] |= bit;
        }
    }
}

// FUNCTION: LEGOINDY 0x00626380
void ResetGizmoFlowBox(GIZFLOW *system, FLOWBOX *box) {
    FLOWBOXGIZMODATA *data;
    i32 i;

    data = (FLOWBOXGIZMODATA *)box->data;
    if ((box->state_flags & FLOWBOX_OUTPUT_ONLY) != 0) {
        return;
    }
    for (i = 0; i < data->gizmo_count; ++i) {
        GizmoActivate(system->gizmo_sys, data->gizmos[i]->gizmo, 0, 1);
    }
}

// FUNCTION: LEGOINDY 0x006263d0
i32 CheckOutputGizmoFlowBox(GIZFLOW *system, FLOWBOX *box, u8 output) {
    FLOWBOXGIZMODATA *data;
    i32 result = 1;
    i32 i;

    data = (FLOWBOXGIZMODATA *)box->data;
    if (((box->state_flags & FLOWBOX_STORY) == 0 && FreePlay == 0) || ((box->state_flags & FLOWBOX_FREEPLAY) == 0 && FreePlay != 0)) {
        return 1;
    }
    for (i = 0; i < data->gizmo_count; ++i) {
        if (!GizmoGetOutput(system->gizmo_sys, data->gizmos[i]->gizmo, output, (box->state_flags >> 12) & 1)) {
            result = 0;
        }
    }
    return result;
}

// GLOBAL: LEGOINDY 0x00ad27b4
static u8 gizflow_loop_checksum = 0;

// FUNCTION: LEGOINDY 0x00626460
extern "C" u8 GizFlow_NextLoopChecksum(void) {
    return ++gizflow_loop_checksum;
}

// FUNCTION: LEGOINDY 0x00626500
static void ResetForLoopEx(GIZFLOW *flow, FLOWBOX *root, FLOWBOX *box, i32 checksum) {
    FLOWBOXGIZMODATA *data;
    i32 i;

    if (box == root || box->loop_checksum == checksum) {
        return;
    }
    box->loop_checksum = checksum;
    if (box->type == 0 && (box->state_flags & FLOWBOX_OUTPUT_ONLY) == 0 && box->data != NULL) {
        data = (FLOWBOXGIZMODATA *)box->data;
        for (i = 0; i < data->gizmo_count; ++i) {
            GizmoActivate(flow->gizmo_sys, data->gizmos[i]->gizmo, 0, 1);
        }
    }
    for (i = 0; i < box->child_count; ++i) {
        ResetForLoopEx(flow, root, box->children[i], checksum);
    }
}

// Not paired with a LIJ1 address: the functions here need it.
i32 ProcessConditionFlowBox(GIZFLOW *flow, FLOWBOX *box, u8 frame) {
    FLOWBOXCONDITION *condition = (FLOWBOXCONDITION *)box->data;
    i32 i;
    FLOWBOX **parents;
    u8 *outputs;
    i32 satisfied = 1;

    if (condition != NULL) {
        i32 count = 0;
        i32 required = 0;
        switch (condition->operation) {
            case 0:
                if (box->parent_count != 0) {
                    parents = box->parents;
                    outputs = box->output_indices;
                    for (i = 0; i < box->parent_count; ++i, ++parents, ++outputs) {
                        if (!flowbox_callbacks[(*parents)->type].check_output(flow, *parents, *outputs)) {
                            satisfied = 0;
                            break;
                        }
                    }
                }
                break;
            case 1:
                required = 1;
                /* fall through */
            case 3:
            case 5:
                if (required == 0) {
                    required = condition->threshold;
                }
                if (box->parent_count != 0) {
                    parents = box->parents;
                    outputs = box->output_indices;
                    for (i = 0; i < box->parent_count; ++i, ++parents, ++outputs) {
                        if (flowbox_callbacks[(*parents)->type].check_output(flow, *parents, *outputs)) {
                            ++count;
                        }
                    }
                    if (condition->operation == 5) {
                        if (count != required) {
                            satisfied = 0;
                        }
                    } else if (count < required) {
                        satisfied = 0;
                    }
                } else if (required != 0) {
                    satisfied = 0;
                }
                break;
            case 2:
                if (box->parent_count != 0) {
                    parents = box->parents;
                    outputs = box->output_indices;
                    for (i = 0; i < box->parent_count; ++i, ++parents, ++outputs) {
                        if (flowbox_callbacks[(*parents)->type].check_output(flow, *parents, *outputs)) {
                            satisfied = 0;
                            break;
                        }
                    }
                }
                break;
            case 4:
                if (box->output_state) {
                    required = box->parent_count - box->loop_parent_count;
                } else {
                    required = box->parent_count;
                }
                if (required == 0 && !box->output_state) {
                    required = box->parent_count;
                }
                if (box->parent_count != 0) {
                    parents = box->parents;
                    outputs = box->output_indices;
                    for (i = 0; i < box->parent_count; ++i, ++parents, ++outputs) {
                        if (flowbox_callbacks[(*parents)->type].check_output(flow, *parents, *outputs)) {
                            ++count;
                        }
                    }
                    if (count < required) {
                        satisfied = 0;
                    }
                }
                break;
        }
    } else if (box->parent_count != 0) {
        parents = box->parents;
        outputs = box->output_indices;
        for (i = 0; i < box->parent_count; ++i, ++parents, ++outputs) {
            if (!flowbox_callbacks[(*parents)->type].check_output(flow, *parents, *outputs)) {
                satisfied = 0;
                break;
            }
        }
    }
    if (satisfied != 0) {
        if (condition != NULL && condition->operation == 4) {
            for (i = 0; i < box->child_count; ++i) {
                ResetForLoopEx(flow, box, box->children[i], GizFlow_NextLoopChecksum());
            }
        }
        return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x006268a0
extern "C" void CheckIfParentsFinished(GIZFLOW *system, FLOWBOX *box) {
    i32 i;
    for (i = 0; i < box->parent_count; ++i) {
        FLOWBOX *parent = box->parents[i];
        u32 flags = parent->state_flags;
        i32 child_index;
        i32 finished;
        if ((flags & 0x20) == 0) {
            continue;
        }
        finished = 1;
        for (child_index = 0; child_index < parent->child_count; ++child_index) {
            u32 child_flags;
            if (!finished) {
                break;
            }
            child_flags = parent->children[child_index]->state_flags;
            if ((child_flags & (FLOWBOX_REVERSE | FLOWBOX_REVERSE_INVISIBLE)) == 0) {
                if ((child_flags & FLOWBOX_ENABLED) != 0 && parent->children[child_index] != box) {
                    finished = 0;
                }
            } else if ((child_flags & 2) == 0 || (child_flags & 0x100) != 0) {
                finished = 0;
            }
        }
        if (!finished) {
            continue;
        }
        if ((flags & FLOWBOX_END_INVISIBLE) != 0) {
            FLOWBOXGIZMODATA *data = (FLOWBOXGIZMODATA *)parent->data;
            i32 j;
            for (j = 0; j < data->gizmo_count; ++j) {
                GizmoSetVisibility(system->gizmo_sys, data->gizmos[j]->gizmo, 0, 1);
            }
        } else if ((flags & FLOWBOX_END_DEACTIVATED) != 0) {
            FLOWBOXGIZMODATA *data = (FLOWBOXGIZMODATA *)parent->data;
            i32 j;
            for (j = 0; j < data->gizmo_count; ++j) {
                GizmoActivate(system->gizmo_sys, data->gizmos[j]->gizmo, 0, 1);
            }
        }
        flags = parent->state_flags;
        if ((flags & FLOWBOX_REVERSE) != 0) {
            parent->state_flags = flags & 0xfeff;
            CheckIfParentsFinished(system, parent);
        }
        parent->state_flags &= 0xffdf;
    }
}

// FUNCTION: LEGOINDY 0x00626a90
void PerformActionFlowBox(GIZFLOW *system, FLOWBOX *box) {
    FLOWBOXACTION *action;
    if (box == NULL || box->type != 2) {
        return;
    }
    for (action = (FLOWBOXACTION *)box->data; action != NULL; action = action->next) {
        if (action->definition != NULL && action->definition->action_fn != NULL) {
            LOG_INFO_IF(GameTimer.update_count < 2, "Giz action before: definition=%p function=%p", action->definition,
                        (void *)action->definition->action_fn);
            action->definition->action_fn(system, box, action->parameters, action->parameter_count);
            LOG_INFO_IF(GameTimer.update_count < 2, "Giz action after: system=%p box=%p", system, box);
        }
    }
}

// FUNCTION: LEGOINDY 0x00626ae0
i32 CheckOutputActionFlowBox(GIZFLOW *system, FLOWBOX *box, u8 output) {
    return box->finished;
}

// FUNCTION: LEGOINDY 0x00628330
i32 ProcessGizmoFlowBox(GIZFLOW *system, FLOWBOX *box, u8 frame) {
    FLOWBOXGIZMODATA *data;
    u32 flags;
    i32 i;
    if (box->parent_count != 0) {
        FLOWBOX **parents = box->parents;
        u8 *outputs = box->output_indices;
        for (i = 0; i < box->parent_count; ++i, ++parents, ++outputs) {
            FLOWBOX *parent = *parents;
            if (!flowbox_callbacks[parent->type].check_output(system, parent, *outputs)) {
                return 0;
            }
        }
    }
    CheckIfParentsFinished(system, box);
    flags = box->state_flags;
    if ((flags & FLOWBOX_OUTPUT_ONLY) != 0 || ((flags & FLOWBOX_STORY) == 0 && FreePlay == 0) ||
        ((flags & FLOWBOX_FREEPLAY) == 0 && FreePlay != 0)) {
        return 1;
    }
    data = (FLOWBOXGIZMODATA *)box->data;
    for (i = 0; i < data->gizmo_count; ++i) {
        GizmoActivate(system->gizmo_sys, data->gizmos[i]->gizmo, 1, 1);
    }
    return 1;
}

// FUNCTION: LEGOINDY 0x00628400
i32 ProcessActionFlowBox(GIZFLOW *system, FLOWBOX *box, u8 frame) {
    i32 i;
    if (box->parent_count != 0) {
        FLOWBOX **parents = box->parents;
        u8 *outputs = box->output_indices;
        for (i = 0; i < box->parent_count; ++i, ++parents, ++outputs) {
            FLOWBOX *parent = *parents;
            if (!flowbox_callbacks[parent->type].check_output(system, parent, *outputs)) {
                return 0;
            }
        }
    }
    PerformActionFlowBox(system, box);
    return 1;
}

// FUNCTION: LEGOINDY 0x00628270
void ProcessGizFlow(GIZFLOW *system, f32 delta_time) {
    FLOWBOX *box;
    i32 i;
    if (system == NULL) {
        return;
    }
    ++system->frame;
    box = system->flowboxes;
    for (i = 0; i < system->flowbox_count; ++i, ++box) {
        if (box->last_process_frame != system->frame && ((box->state_flags & FLOWBOX_ENABLED) != 0 || (box->state_flags & 0x100) != 0)) {
            ProcessFlowBox(system, box, system->frame);
        }
        box->last_process_frame = system->frame;
    }
}

// FUNCTION: LEGOINDY 0x006282d0
FLOWBOX *FlowBoxFindByName(GIZFLOW *system, char *name) {
    i32 i;
    if (system == NULL || name == NULL) {
        return NULL;
    }
    for (i = 0; i < system->flowbox_count; ++i) {
        if (NuStrICmp(system->flowboxes[i].name, name) == 0) {
            return &system->flowboxes[i];
        }
    }
    return NULL;
}

// FUNCTION: LEGOINDY 0x00627db0
void ResetGizFlowPointers(GIZFLOW *system) {
    FLOWBOX *box;
    i32 i;
    if (system == NULL || system->flowbox_count == 0) {
        return;
    }
    box = system->flowboxes;
    for (i = 0; i < system->flowbox_count; ++i, ++box) {
        FLOWBOXGIZMODATA *data;
        i32 j;
        if (box->type != 0) {
            continue;
        }
        data = (FLOWBOXGIZMODATA *)box->data;
        for (j = 0; j < data->gizmo_count; ++j) {
            if (data->gizmos[j]->gizmo != NULL) {
                data->gizmos[j]->gizmo =
                    GizmoFindByName((GIZMOSYS *)system->gizmo_sys, ((GIZMO *)data->gizmos[j]->gizmo)->type_id, data->gizmos[j]->name);
            } else {
                void *found = GizmoFindByName((GIZMOSYS *)system->gizmo_sys, -1, data->gizmos[j]->name);
                data->gizmos[j]->gizmo = found;
                if (data->gizmos[j]->gizmo != NULL && !box->enabled) {
                    if (flowbox_callbacks[box->type].reset != NULL) {
                        flowbox_callbacks[box->type].reset(system, box);
                    }
                    if ((box->state_flags & FLOWBOX_ENABLED) == 0 && (box->state_flags & FLOWBOX_START_INVISIBLE) != 0 && box->type == 0) {
                        GizmoSetVisibility(system->gizmo_sys, data->gizmos[j]->gizmo, 0, 1);
                    }
                }
            }
        }
    }
}

// FUNCTION: LEGOINDY 0x00627f70
extern "C" void SetGizFlowVisible(GIZFLOW *system) {
    FLOWBOX *box;
    FLOWBOXGIZMODATA *data;
    FLOWBOXGIZMOREF *ref;
    i32 i;
    i32 j;

    if (system == NULL) {
        return;
    }
    box = system->flowboxes;
    for (i = 0; i < system->flowbox_count; ++i, ++box) {
        if (box->type == 0 && box->data != NULL) {
            data = (FLOWBOXGIZMODATA *)box->data;
            for (j = 0; j < data->gizmo_count; ++j) {
                ref = data->gizmos[j];
                if (ref != NULL && ref->gizmo != NULL) {
                    GizmoSetVisibility(system->gizmo_sys, ref->gizmo, 1, 1);
                }
            }
        }
    }
}

// GLOBAL: LEGOINDY 0x00ad2798
static VARIPTR *load_buff = 0;
// GLOBAL: LEGOINDY 0x00ad279c
static VARIPTR *load_endbuff = 0;
// GLOBAL: LEGOINDY 0x00ad26c4
static i32 load_conditiontype = 0;
// GLOBAL: LEGOINDY 0x00ad2640
static i8 load_conditionParam = 0;
// GLOBAL: LEGOINDY 0x00ad2794
GIZACTIONDEF *gizactiondefs = 0;

// FUNCTION: LEGOINDY 0x00627770
extern "C" void GizFlow_LoadCondition(void) {
    FLOWBOXCONDITION *condition = (FLOWBOXCONDITION *)GizmoBufferAlloc(load_buff, load_endbuff, 4);
    if (condition != NULL) {
        condition->operation = load_conditiontype;
        condition->threshold = load_conditionParam;
    }
}

// GLOBAL: LEGOINDY 0x00938fe4
const FLOWBOX_CALLBACKS flowbox_callbacks[3] = {
    {ResetGizmoFlowBox, ProcessGizmoFlowBox, CheckOutputGizmoFlowBox},
    {NULL, ProcessConditionFlowBox, CheckOutputConditionFlowBox},
    {NULL, ProcessActionFlowBox, CheckOutputActionFlowBox},
};

// FUNCTION: LEGOINDY 0x00627bd0
void RegisterGizActions(GIZACTIONDEF *definitions) {
    gizactiondefs = definitions;
}
