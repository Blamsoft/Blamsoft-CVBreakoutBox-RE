// CV Breakout Box Outputs
// Copyright 2013 Blamsoft, Inc.
class outputs_t {
public:
    // custom_properties
    int led_gate_in_1;
    int led_gate_in_2;
    int led_gate_in_3;
    int led_gate_in_4;
    int led_gate_in_5;
    int led_gate_in_6;
    int led_gate_in_7;
    int led_gate_in_8;
    int led_gate_out_1;
    int led_gate_out_2;
    int led_gate_out_3;
    int led_gate_out_4;
    int led_gate_out_5;
    int led_gate_out_6;
    int led_gate_out_7;
    int led_gate_out_8;
    // cv out values
    double cv_out_polygate;
    double cv_out_polynote;
    double cv_out_gate_1;
    double cv_out_gate_2;
    double cv_out_gate_3;
    double cv_out_gate_4;
    double cv_out_gate_5;
    double cv_out_gate_6;
    double cv_out_gate_7;
    double cv_out_gate_8;
    double cv_out_note_1;
    double cv_out_note_2;
    double cv_out_note_3;
    double cv_out_note_4;
    double cv_out_note_5;
    double cv_out_note_6;
    double cv_out_note_7;
    double cv_out_note_8;
    // constructor
    outputs_t(void) :
        led_gate_in_1(0),
        led_gate_in_2(0),
        led_gate_in_3(0),
        led_gate_in_4(0),
        led_gate_in_5(0),
        led_gate_in_6(0),
        led_gate_in_7(0),
        led_gate_in_8(0),
        led_gate_out_1(0),
        led_gate_out_2(0),
        led_gate_out_3(0),
        led_gate_out_4(0),
        led_gate_out_5(0),
        led_gate_out_6(0),
        led_gate_out_7(0),
        led_gate_out_8(0),
        cv_out_polygate(0.0),
        cv_out_polynote(0.0),
        cv_out_gate_1(0.0),
        cv_out_gate_2(0.0),
        cv_out_gate_3(0.0),
        cv_out_gate_4(0.0),
        cv_out_gate_5(0.0),
        cv_out_gate_6(0.0),
        cv_out_gate_7(0.0),
        cv_out_gate_8(0.0),
        cv_out_note_1(0.0),
        cv_out_note_2(0.0),
        cv_out_note_3(0.0),
        cv_out_note_4(0.0),
        cv_out_note_5(0.0),
        cv_out_note_6(0.0),
        cv_out_note_7(0.0),
        cv_out_note_8(0.0)
    {}
    // copy
    void copy(outputs_t *newData) {
        led_gate_in_1 = newData->led_gate_in_1;
        led_gate_in_2 = newData->led_gate_in_2;
        led_gate_in_3 = newData->led_gate_in_3;
        led_gate_in_4 = newData->led_gate_in_4;
        led_gate_in_5 = newData->led_gate_in_5;
        led_gate_in_6 = newData->led_gate_in_6;
        led_gate_in_7 = newData->led_gate_in_7;
        led_gate_in_8 = newData->led_gate_in_8;
        led_gate_out_1 = newData->led_gate_out_1;
        led_gate_out_2 = newData->led_gate_out_2;
        led_gate_out_3 = newData->led_gate_out_3;
        led_gate_out_4 = newData->led_gate_out_4;
        led_gate_out_5 = newData->led_gate_out_5;
        led_gate_out_6 = newData->led_gate_out_6;
        led_gate_out_7 = newData->led_gate_out_7;
        led_gate_out_8 = newData->led_gate_out_8;
        cv_out_polygate = newData->cv_out_polygate;
        cv_out_polynote = newData->cv_out_polynote;
        cv_out_gate_1 = newData->cv_out_gate_1;
        cv_out_gate_2 = newData->cv_out_gate_2;
        cv_out_gate_3 = newData->cv_out_gate_3;
        cv_out_gate_4 = newData->cv_out_gate_4;
        cv_out_gate_5 = newData->cv_out_gate_5;
        cv_out_gate_6 = newData->cv_out_gate_6;
        cv_out_gate_7 = newData->cv_out_gate_7;
        cv_out_gate_8 = newData->cv_out_gate_8;
        cv_out_note_1 = newData->cv_out_note_1;
        cv_out_note_2 = newData->cv_out_note_2;
        cv_out_note_3 = newData->cv_out_note_3;
        cv_out_note_4 = newData->cv_out_note_4;
        cv_out_note_5 = newData->cv_out_note_5;
        cv_out_note_6 = newData->cv_out_note_6;
        cv_out_note_7 = newData->cv_out_note_7;
        cv_out_note_8 = newData->cv_out_note_8;
    }
};


