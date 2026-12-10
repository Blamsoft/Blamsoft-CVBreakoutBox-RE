// CV Breakout Box Properties
// Copyright 2013 Blamsoft, Inc.

class data_t {
private:
    int counter;
public:
    // environment
    int master_tune;
    double master_tune_value;
    int system_sample_rate;
    // transport
    double tempo;
    // custom_properties
    // connections
    bool cv_in_gate_1_connected;
    bool cv_in_gate_2_connected;
    bool cv_in_gate_3_connected;
    bool cv_in_gate_4_connected;
    bool cv_in_gate_5_connected;
    bool cv_in_gate_6_connected;
    bool cv_in_gate_7_connected;
    bool cv_in_gate_8_connected;
    bool cv_in_note_1_connected;
    bool cv_in_note_2_connected;
    bool cv_in_note_3_connected;
    bool cv_in_note_4_connected;
    bool cv_in_note_5_connected;
    bool cv_in_note_6_connected;
    bool cv_in_note_7_connected;
    bool cv_in_note_8_connected;
    bool cv_in_polygate_connected;
    bool cv_in_polynote_connected;
    bool cv_out_polygate_connected;
    bool cv_out_polynote_connected;
    bool cv_out_gate_1_connected;
    bool cv_out_gate_2_connected;
    bool cv_out_gate_3_connected;
    bool cv_out_gate_4_connected;
    bool cv_out_gate_5_connected;
    bool cv_out_gate_6_connected;
    bool cv_out_gate_7_connected;
    bool cv_out_gate_8_connected;
    bool cv_out_note_1_connected;
    bool cv_out_note_2_connected;
    bool cv_out_note_3_connected;
    bool cv_out_note_4_connected;
    bool cv_out_note_5_connected;
    bool cv_out_note_6_connected;
    bool cv_out_note_7_connected;
    bool cv_out_note_8_connected;
    // cv in values
    double cv_in_gate_1_value;
    double cv_in_gate_2_value;
    double cv_in_gate_3_value;
    double cv_in_gate_4_value;
    double cv_in_gate_5_value;
    double cv_in_gate_6_value;
    double cv_in_gate_7_value;
    double cv_in_gate_8_value;
    double cv_in_note_1_value;
    double cv_in_note_2_value;
    double cv_in_note_3_value;
    double cv_in_note_4_value;
    double cv_in_note_5_value;
    double cv_in_note_6_value;
    double cv_in_note_7_value;
    double cv_in_note_8_value;
    double cv_in_polygate_value;
    double cv_in_polynote_value;
    // processed values
    // constructor
    data_t(void) :
        counter(0),
        // environment
        master_tune(0),
        master_tune_value(0.0),
        system_sample_rate(44100),
        // transport
        tempo(128.0),
        // custom_properties
        // connections
        cv_in_gate_1_connected(false),
        cv_in_gate_2_connected(false),
        cv_in_gate_3_connected(false),
        cv_in_gate_4_connected(false),
        cv_in_gate_5_connected(false),
        cv_in_gate_6_connected(false),
        cv_in_gate_7_connected(false),
        cv_in_gate_8_connected(false),
        cv_in_note_1_connected(false),
        cv_in_note_2_connected(false),
        cv_in_note_3_connected(false),
        cv_in_note_4_connected(false),
        cv_in_note_5_connected(false),
        cv_in_note_6_connected(false),
        cv_in_note_7_connected(false),
        cv_in_note_8_connected(false),
        cv_in_polygate_connected(false),
        cv_in_polynote_connected(false),
        cv_out_polygate_connected(false),
        cv_out_polynote_connected(false),
        cv_out_gate_1_connected(false),
        cv_out_gate_2_connected(false),
        cv_out_gate_3_connected(false),
        cv_out_gate_4_connected(false),
        cv_out_gate_5_connected(false),
        cv_out_gate_6_connected(false),
        cv_out_gate_7_connected(false),
        cv_out_gate_8_connected(false),
        cv_out_note_1_connected(false),
        cv_out_note_2_connected(false),
        cv_out_note_3_connected(false),
        cv_out_note_4_connected(false),
        cv_out_note_5_connected(false),
        cv_out_note_6_connected(false),
        cv_out_note_7_connected(false),
        cv_out_note_8_connected(false),
        // cv in values
        cv_in_gate_1_value(0.0),
        cv_in_gate_2_value(0.0),
        cv_in_gate_3_value(0.0),
        cv_in_gate_4_value(0.0),
        cv_in_gate_5_value(0.0),
        cv_in_gate_6_value(0.0),
        cv_in_gate_7_value(0.0),
        cv_in_gate_8_value(0.0),
        cv_in_note_1_value(0.0),
        cv_in_note_2_value(0.0),
        cv_in_note_3_value(0.0),
        cv_in_note_4_value(0.0),
        cv_in_note_5_value(0.0),
        cv_in_note_6_value(0.0),
        cv_in_note_7_value(0.0),
        cv_in_note_8_value(0.0),
        cv_in_polygate_value(0.0),
        cv_in_polynote_value(0.0)
    {}
    // copy
    void copy(data_t *newData) {
        master_tune = newData->master_tune;
        master_tune_value = newData->master_tune_value;
        system_sample_rate = newData->system_sample_rate;
        tempo = newData->tempo;
        cv_in_gate_1_connected = newData->cv_in_gate_1_connected;
        cv_in_gate_2_connected = newData->cv_in_gate_2_connected;
        cv_in_gate_3_connected = newData->cv_in_gate_3_connected;
        cv_in_gate_4_connected = newData->cv_in_gate_4_connected;
        cv_in_gate_5_connected = newData->cv_in_gate_5_connected;
        cv_in_gate_6_connected = newData->cv_in_gate_6_connected;
        cv_in_gate_7_connected = newData->cv_in_gate_7_connected;
        cv_in_gate_8_connected = newData->cv_in_gate_8_connected;
        cv_in_note_1_connected = newData->cv_in_note_1_connected;
        cv_in_note_2_connected = newData->cv_in_note_2_connected;
        cv_in_note_3_connected = newData->cv_in_note_3_connected;
        cv_in_note_4_connected = newData->cv_in_note_4_connected;
        cv_in_note_5_connected = newData->cv_in_note_5_connected;
        cv_in_note_6_connected = newData->cv_in_note_6_connected;
        cv_in_note_7_connected = newData->cv_in_note_7_connected;
        cv_in_note_8_connected = newData->cv_in_note_8_connected;
        cv_in_polygate_connected = newData->cv_in_polygate_connected;
        cv_in_polynote_connected = newData->cv_in_polynote_connected;
        cv_out_polygate_connected = newData->cv_out_polygate_connected;
        cv_out_polynote_connected = newData->cv_out_polynote_connected;
        cv_out_gate_1_connected = newData->cv_out_gate_1_connected;
        cv_out_gate_2_connected = newData->cv_out_gate_2_connected;
        cv_out_gate_3_connected = newData->cv_out_gate_3_connected;
        cv_out_gate_4_connected = newData->cv_out_gate_4_connected;
        cv_out_gate_5_connected = newData->cv_out_gate_5_connected;
        cv_out_gate_6_connected = newData->cv_out_gate_6_connected;
        cv_out_gate_7_connected = newData->cv_out_gate_7_connected;
        cv_out_gate_8_connected = newData->cv_out_gate_8_connected;
        cv_out_note_1_connected = newData->cv_out_note_1_connected;
        cv_out_note_2_connected = newData->cv_out_note_2_connected;
        cv_out_note_3_connected = newData->cv_out_note_3_connected;
        cv_out_note_4_connected = newData->cv_out_note_4_connected;
        cv_out_note_5_connected = newData->cv_out_note_5_connected;
        cv_out_note_6_connected = newData->cv_out_note_6_connected;
        cv_out_note_7_connected = newData->cv_out_note_7_connected;
        cv_out_note_8_connected = newData->cv_out_note_8_connected;
        cv_in_gate_1_value = newData->cv_in_gate_1_value;
        cv_in_gate_2_value = newData->cv_in_gate_2_value;
        cv_in_gate_3_value = newData->cv_in_gate_3_value;
        cv_in_gate_4_value = newData->cv_in_gate_4_value;
        cv_in_gate_5_value = newData->cv_in_gate_5_value;
        cv_in_gate_6_value = newData->cv_in_gate_6_value;
        cv_in_gate_7_value = newData->cv_in_gate_7_value;
        cv_in_gate_8_value = newData->cv_in_gate_8_value;
        cv_in_note_1_value = newData->cv_in_note_1_value;
        cv_in_note_2_value = newData->cv_in_note_2_value;
        cv_in_note_3_value = newData->cv_in_note_3_value;
        cv_in_note_4_value = newData->cv_in_note_4_value;
        cv_in_note_5_value = newData->cv_in_note_5_value;
        cv_in_note_6_value = newData->cv_in_note_6_value;
        cv_in_note_7_value = newData->cv_in_note_7_value;
        cv_in_note_8_value = newData->cv_in_note_8_value;
        cv_in_polygate_value = newData->cv_in_polygate_value;
        cv_in_polynote_value = newData->cv_in_polynote_value;
    }
    // tick
    void tick(int divider) {
        if (counter == 0) {
            counter = divider;
            counter--;
        }
        else {
            counter--;
            return;
        }
        // Calculate filtered properties and ranged values
    }
};


