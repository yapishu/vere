// Offline Groups probe. Only the grab driver enables tracing.
#pragma once
extern int lm_on;
extern uint64_t lm_ops;
void lm_ut(int kind, u3_noun key, u3_weak hit);
void lm_end(u3_noun key, u3_noun product, int save);
void lm_jet(u3_noun product, int kind, const char *name);
void lm_begin(const char *file);
void lm_finish(void);
void lm_reset(void);
