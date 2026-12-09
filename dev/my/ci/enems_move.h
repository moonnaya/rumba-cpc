// MTE MK1 (la Churrera) v5.0
// Copyleft 2010-2014, 2020 by the Mojon Twins

case 5:
    // status 0: perro dormido
    // status 1: se despierta
    // status 2: camina
    // status 3: se para a hacer cositas pipi
    // status 4: se para a hacer cositas popo

    if (dog_status == 0) {
        active = 0;
        if (dog_time_sleeping <= dog_current_time_sleep) {
            dog_coords_index = 0;
            dog_status = 1;
            _x = dog_path_x [0];
	        _y = dog_path_y [0];
            _t = 2;
            _n = 0;
            update_tile();
        } else {
            dog_sleep ();
            dog_current_time_sleep++;
        }
    } else if (dog_status == 1) {
        active = 1;
        dog_status = 2;
        update_dog_target ();
        _en_x = dog_path_x [0] << 4;
        _en_y = dog_path_y [0] << 4;
    } else if (dog_status == 2) {
        active = 1;
        move_dog ();

        if (isDogInTarget ()) {
            update_dog_target ();
        }

        //cambio de tile? que este alineado a tile
        if (_en_x >> 4 != dog_t_x || _en_y >> 4 != dog_t_y 
        && (_en_x & 16 && _en_y & 16)) {
            dog_t_x = _en_x >> 4;
            dog_t_y = _en_y >> 4;
            dirty(dog_dirty);
        }
    } else if (dog_status == 3 || dog_status == 4) {
        if (dog_current_time_waiting == 0) {
            dog_last_x = _en_x;
            dog_last_y = _en_y;
            _en_x = 255;
            _en_y = 255;
            _x = dog_last_x >> 4;
            _y = dog_last_y >> 4;
            if (_en_direction == 1 || _en_direction == 3) {
                _t = 11;
            } else if (_en_direction == 2) {
                _t = 12;
            } else if (_en_direction == 4) {
                _t = 14;
            }
            _n = 8;
            update_tile();
            dog_current_time_waiting++;
        } else if (dog_time_waiting <= dog_current_time_waiting) {
            dog_current_time_waiting = 0;
            _en_x = dog_last_x;
            _en_y = dog_last_y;
           
	        if (dog_status == 3) {
                ooops(42);
            } else if (dog_status == 4) {
                ooops(1);
            }
            dog_status = 2;
        } else {
            dog_current_time_waiting++;
        }
        
    }
    break;


    