#ifndef NAMUR_LOGIC_H
#define NAMUR_LOGIC_H

#include "namur_config.h"
#include "namur_types.h"

void namur_init(namur_state_t *state);
void namur_process(const namur_inputs_t *inputs,
                   namur_state_t *state,
                   namur_outputs_t *outputs);

#endif /* NAMUR_LOGIC_H */
