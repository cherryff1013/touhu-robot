#ifndef ENCODER_H
#define ENCODER_H

void encoder_get_clear(void);

extern int encoder_left_top, encoder_right_top,
    encoder_left_bottom, encoder_right_bottom;
extern int encoder_total_left_top, encoder_total_right_top,
    encoder_total_left_bottom, encoder_total_right_bottom;

#endif // ENCODER_H
