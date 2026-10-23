{
  "version": 1,
  "symbols": [
    {
      "id": "arduino_1",
      "type": "reg:arduino-uno",
      "ref": "U1",
      "x": 45,
      "y": 100,
      "rotation": 0,
      "mirror": false
    },
    {
      "id": "lcd_1",
      "type": "reg:lcd-1602-i2c",
      "ref": "U2",
      "x": 185,
      "y": 50,
      "rotation": 0,
      "mirror": false
    },
    {
      "id": "bat_12",
      "type": "reg:battery-12v",
      "ref": "U3",
      "x": 430,
      "y": 60,
      "rotation": 0,
      "mirror": false
    },
    {
      "id": "btn_ok",
      "type": "reg:push-button",
      "ref": "U4",
      "x": 110,
      "y": 65,
      "rotation": 0,
      "mirror": false
    },
    {
      "id": "btn_cancel",
      "type": "reg:push-button",
      "ref": "U5",
      "x": 110,
      "y": 90,
      "rotation": 0,
      "mirror": false
    },
    {
      "id": "btn_plus",
      "type": "reg:push-button",
      "ref": "U6",
      "x": 110,
      "y": 115,
      "rotation": 0,
      "mirror": false
    },
    {
      "id": "btn_minus",
      "type": "reg:push-button",
      "ref": "U7",
      "x": 110,
      "y": 140,
      "rotation": 0,
      "mirror": false
    },
    {
      "id": "q_heat",
      "type": "reg:mosfet-irlz44n",
      "ref": "U8",
      "x": 430,
      "y": 175,
      "rotation": 0,
      "mirror": false
    },
    {
      "id": "r_gate",
      "type": "resistor",
      "ref": "R1",
      "x": 375,
      "y": 175,
      "rotation": 0,
      "value": "220",
      "mirror": false
    },
    {
      "id": "r_gpulldown",
      "type": "resistor",
      "ref": "R2",
      "x": 480,
      "y": 175,
      "rotation": 0,
      "value": "10k",
      "mirror": false
    },
    {
      "id": "r_bulb_hot1",
      "type": "resistor",
      "ref": "R3",
      "x": 430,
      "y": 105,
      "rotation": 0,
      "value": "24",
      "mirror": false
    },
    {
      "id": "r_bulb_hot2",
      "type": "resistor",
      "ref": "R4",
      "x": 480,
      "y": 105,
      "rotation": 0,
      "value": "4.7",
      "mirror": false
    },
    {
      "id": "pot_lm35",
      "type": "reg:potentiometer-10000",
      "ref": "U9",
      "x": 185,
      "y": 105,
      "rotation": 0,
      "mirror": false
    },
    {
      "id": "r_lm35_iso_a0",
      "type": "resistor",
      "ref": "R5",
      "x": 285,
      "y": 105,
      "rotation": 0,
      "value": "2.2k",
      "mirror": false
    },
    {
      "id": "r_lm35_iso_a1",
      "type": "resistor",
      "ref": "R6",
      "x": 285,
      "y": 150,
      "rotation": 0,
      "value": "2.2k",
      "mirror": false
    },
    {
      "id": "r_lm35_bias",
      "type": "resistor",
      "ref": "R7",
      "x": 185,
      "y": 150,
      "rotation": 0,
      "value": "10k",
      "mirror": false
    },
    {
      "id": "r_dist1",
      "type": "resistor",
      "ref": "R8",
      "x": 45,
      "y": 220,
      "rotation": 0,
      "value": "10k",
      "mirror": false
    },
    {
      "id": "r_dist2",
      "type": "resistor",
      "ref": "R9",
      "x": 95,
      "y": 220,
      "rotation": 0,
      "value": "10k",
      "mirror": false
    },
    {
      "id": "r_dist3",
      "type": "resistor",
      "ref": "R10",
      "x": 145,
      "y": 220,
      "rotation": 0,
      "value": "10k",
      "mirror": false
    },
    {
      "id": "r_dist4",
      "type": "resistor",
      "ref": "R11",
      "x": 195,
      "y": 220,
      "rotation": 0,
      "value": "10k",
      "mirror": false
    },
    {
      "id": "r_dist5",
      "type": "resistor",
      "ref": "R12",
      "x": 245,
      "y": 220,
      "rotation": 0,
      "value": "10k",
      "mirror": false
    },
    {
      "id": "c_a0",
      "type": "capacitor",
      "ref": "C1",
      "x": 330,
      "y": 105,
      "rotation": 0,
      "value": "100n",
      "mirror": false
    },
    {
      "id": "c_a1",
      "type": "capacitor",
      "ref": "C2",
      "x": 330,
      "y": 150,
      "rotation": 0,
      "value": "100n",
      "mirror": false
    },
    {
      "id": "c_vcc",
      "type": "capacitor",
      "ref": "C3",
      "x": 230,
      "y": 105,
      "rotation": 0,
      "value": "100n",
      "mirror": false
    }
  ],
  "wires": [
    {
      "id": "bbs_w_0",
      "points": [
        {
          "x": 39,
          "y": 89
        },
        {
          "x": 35,
          "y": 89
        }
      ],
      "net": "BTN_OK"
    },
    {
      "id": "bbs_w_1",
      "points": [
        {
          "x": 39,
          "y": 91
        },
        {
          "x": 35,
          "y": 91
        }
      ],
      "net": "BTN_CANCEL"
    },
    {
      "id": "bbs_w_2",
      "points": [
        {
          "x": 39,
          "y": 93
        },
        {
          "x": 35,
          "y": 93
        }
      ],
      "net": "BTN_PLUS"
    },
    {
      "id": "bbs_w_3",
      "points": [
        {
          "x": 39,
          "y": 95
        },
        {
          "x": 35,
          "y": 95
        }
      ],
      "net": "BTN_MINUS"
    },
    {
      "id": "bbs_w_4",
      "points": [
        {
          "x": 39,
          "y": 103
        },
        {
          "x": 35,
          "y": 103
        }
      ],
      "net": "HEATPWM"
    },
    {
      "id": "bbs_w_5",
      "points": [
        {
          "x": 39,
          "y": 105
        },
        {
          "x": 35,
          "y": 105
        }
      ],
      "net": "DISTCTRL"
    },
    {
      "id": "bbs_w_6",
      "points": [
        {
          "x": 39,
          "y": 113
        },
        {
          "x": 35,
          "y": 113
        }
      ],
      "net": "I2C_SDA"
    },
    {
      "id": "bbs_w_7",
      "points": [
        {
          "x": 39,
          "y": 115
        },
        {
          "x": 35,
          "y": 115
        }
      ],
      "net": "I2C_SCL"
    },
    {
      "id": "bbs_w_8",
      "points": [
        {
          "x": 51,
          "y": 85
        },
        {
          "x": 55,
          "y": 85
        }
      ],
      "net": "A0"
    },
    {
      "id": "bbs_w_9",
      "points": [
        {
          "x": 51,
          "y": 87
        },
        {
          "x": 55,
          "y": 87
        }
      ],
      "net": "A1"
    },
    {
      "id": "bbs_w_10",
      "points": [
        {
          "x": 51,
          "y": 97
        },
        {
          "x": 55,
          "y": 97
        }
      ],
      "net": "V5"
    },
    {
      "id": "bbs_w_11",
      "points": [
        {
          "x": 51,
          "y": 103
        },
        {
          "x": 55,
          "y": 103
        }
      ],
      "net": "GND"
    },
    {
      "id": "bbs_w_12",
      "points": [
        {
          "x": 179,
          "y": 49
        },
        {
          "x": 175,
          "y": 49
        }
      ],
      "net": "GND"
    },
    {
      "id": "bbs_w_13",
      "points": [
        {
          "x": 179,
          "y": 51
        },
        {
          "x": 175,
          "y": 51
        }
      ],
      "net": "V5"
    },
    {
      "id": "bbs_w_14",
      "points": [
        {
          "x": 191,
          "y": 49
        },
        {
          "x": 195,
          "y": 49
        }
      ],
      "net": "I2C_SDA"
    },
    {
      "id": "bbs_w_15",
      "points": [
        {
          "x": 191,
          "y": 51
        },
        {
          "x": 195,
          "y": 51
        }
      ],
      "net": "I2C_SCL"
    },
    {
      "id": "bbs_w_16",
      "points": [
        {
          "x": 424,
          "y": 60
        },
        {
          "x": 420,
          "y": 60
        }
      ],
      "net": "V12"
    },
    {
      "id": "bbs_w_17",
      "points": [
        {
          "x": 436,
          "y": 60
        },
        {
          "x": 440,
          "y": 60
        }
      ],
      "net": "GND"
    },
    {
      "id": "bbs_w_18",
      "points": [
        {
          "x": 104,
          "y": 64
        },
        {
          "x": 100,
          "y": 64
        }
      ],
      "net": "GND"
    },
    {
      "id": "bbs_w_19",
      "points": [
        {
          "x": 104,
          "y": 66
        },
        {
          "x": 100,
          "y": 66
        }
      ],
      "net": "GND"
    },
    {
      "id": "bbs_w_20",
      "points": [
        {
          "x": 116,
          "y": 64
        },
        {
          "x": 120,
          "y": 64
        }
      ],
      "net": "BTN_OK"
    },
    {
      "id": "bbs_w_21",
      "points": [
        {
          "x": 116,
          "y": 66
        },
        {
          "x": 120,
          "y": 66
        }
      ],
      "net": "BTN_OK"
    },
    {
      "id": "bbs_w_22",
      "points": [
        {
          "x": 104,
          "y": 89
        },
        {
          "x": 100,
          "y": 89
        }
      ],
      "net": "GND"
    },
    {
      "id": "bbs_w_23",
      "points": [
        {
          "x": 104,
          "y": 91
        },
        {
          "x": 100,
          "y": 91
        }
      ],
      "net": "GND"
    },
    {
      "id": "bbs_w_24",
      "points": [
        {
          "x": 116,
          "y": 89
        },
        {
          "x": 120,
          "y": 89
        }
      ],
      "net": "BTN_CANCEL"
    },
    {
      "id": "bbs_w_25",
      "points": [
        {
          "x": 116,
          "y": 91
        },
        {
          "x": 120,
          "y": 91
        }
      ],
      "net": "BTN_CANCEL"
    },
    {
      "id": "bbs_w_26",
      "points": [
        {
          "x": 104,
          "y": 114
        },
        {
          "x": 100,
          "y": 114
        }
      ],
      "net": "GND"
    },
    {
      "id": "bbs_w_27",
      "points": [
        {
          "x": 104,
          "y": 116
        },
        {
          "x": 100,
          "y": 116
        }
      ],
      "net": "GND"
    },
    {
      "id": "bbs_w_28",
      "points": [
        {
          "x": 116,
          "y": 114
        },
        {
          "x": 120,
          "y": 114
        }
      ],
      "net": "BTN_PLUS"
    },
    {
      "id": "bbs_w_29",
      "points": [
        {
          "x": 116,
          "y": 116
        },
        {
          "x": 120,
          "y": 116
        }
      ],
      "net": "BTN_PLUS"
    },
    {
      "id": "bbs_w_30",
      "points": [
        {
          "x": 104,
          "y": 139
        },
        {
          "x": 100,
          "y": 139
        }
      ],
      "net": "GND"
    },
    {
      "id": "bbs_w_31",
      "points": [
        {
          "x": 104,
          "y": 141
        },
        {
          "x": 100,
          "y": 141
        }
      ],
      "net": "GND"
    },
    {
      "id": "bbs_w_32",
      "points": [
        {
          "x": 116,
          "y": 139
        },
        {
          "x": 120,
          "y": 139
        }
      ],
      "net": "BTN_MINUS"
    },
    {
      "id": "bbs_w_33",
      "points": [
        {
          "x": 116,
          "y": 141
        },
        {
          "x": 120,
          "y": 141
        }
      ],
      "net": "BTN_MINUS"
    },
    {
      "id": "bbs_w_34",
      "points": [
        {
          "x": 424,
          "y": 174
        },
        {
          "x": 420,
          "y": 174
        }
      ],
      "net": "GND"
    },
    {
      "id": "bbs_w_35",
      "points": [
        {
          "x": 424,
          "y": 176
        },
        {
          "x": 420,
          "y": 176
        }
      ],
      "net": "GATE"
    },
    {
      "id": "bbs_w_36",
      "points": [
        {
          "x": 436,
          "y": 175
        },
        {
          "x": 440,
          "y": 175
        }
      ],
      "net": "DRAIN"
    },
    {
      "id": "bbs_w_37",
      "points": [
        {
          "x": 375,
          "y": 172
        },
        {
          "x": 375,
          "y": 167
        }
      ],
      "net": "HEATPWM"
    },
    {
      "id": "bbs_w_38",
      "points": [
        {
          "x": 375,
          "y": 178
        },
        {
          "x": 375,
          "y": 183
        }
      ],
      "net": "GATE"
    },
    {
      "id": "bbs_w_39",
      "points": [
        {
          "x": 480,
          "y": 172
        },
        {
          "x": 480,
          "y": 167
        }
      ],
      "net": "GATE"
    },
    {
      "id": "bbs_w_40",
      "points": [
        {
          "x": 480,
          "y": 178
        },
        {
          "x": 480,
          "y": 183
        }
      ],
      "net": "GND"
    },
    {
      "id": "bbs_w_41",
      "points": [
        {
          "x": 430,
          "y": 102
        },
        {
          "x": 430,
          "y": 97
        }
      ],
      "net": "V12"
    },
    {
      "id": "bbs_w_42",
      "points": [
        {
          "x": 430,
          "y": 108
        },
        {
          "x": 430,
          "y": 113
        }
      ],
      "net": "HEAT_MID"
    },
    {
      "id": "bbs_w_43",
      "points": [
        {
          "x": 480,
          "y": 102
        },
        {
          "x": 480,
          "y": 97
        }
      ],
      "net": "HEAT_MID"
    },
    {
      "id": "bbs_w_44",
      "points": [
        {
          "x": 480,
          "y": 108
        },
        {
          "x": 480,
          "y": 113
        }
      ],
      "net": "DRAIN"
    },
    {
      "id": "bbs_w_45",
      "points": [
        {
          "x": 179,
          "y": 104
        },
        {
          "x": 175,
          "y": 104
        }
      ],
      "net": "V5"
    },
    {
      "id": "bbs_w_46",
      "points": [
        {
          "x": 179,
          "y": 106
        },
        {
          "x": 175,
          "y": 106
        }
      ],
      "net": "LM35_SIM"
    },
    {
      "id": "bbs_w_47",
      "points": [
        {
          "x": 191,
          "y": 105
        },
        {
          "x": 195,
          "y": 105
        }
      ],
      "net": "GND"
    },
    {
      "id": "bbs_w_48",
      "points": [
        {
          "x": 285,
          "y": 102
        },
        {
          "x": 285,
          "y": 97
        }
      ],
      "net": "LM35_SIM"
    },
    {
      "id": "bbs_w_49",
      "points": [
        {
          "x": 285,
          "y": 108
        },
        {
          "x": 285,
          "y": 113
        }
      ],
      "net": "A0"
    },
    {
      "id": "bbs_w_50",
      "points": [
        {
          "x": 285,
          "y": 147
        },
        {
          "x": 285,
          "y": 142
        }
      ],
      "net": "LM35_SIM"
    },
    {
      "id": "bbs_w_51",
      "points": [
        {
          "x": 285,
          "y": 153
        },
        {
          "x": 285,
          "y": 158
        }
      ],
      "net": "A1"
    },
    {
      "id": "bbs_w_52",
      "points": [
        {
          "x": 185,
          "y": 147
        },
        {
          "x": 185,
          "y": 142
        }
      ],
      "net": "LM35_SIM"
    },
    {
      "id": "bbs_w_53",
      "points": [
        {
          "x": 185,
          "y": 153
        },
        {
          "x": 185,
          "y": 158
        }
      ],
      "net": "GND"
    },
    {
      "id": "bbs_w_54",
      "points": [
        {
          "x": 45,
          "y": 217
        },
        {
          "x": 45,
          "y": 212
        }
      ],
      "net": "DISTCTRL"
    },
    {
      "id": "bbs_w_55",
      "points": [
        {
          "x": 45,
          "y": 223
        },
        {
          "x": 45,
          "y": 228
        }
      ],
      "net": "SHUNT_J1"
    },
    {
      "id": "bbs_w_56",
      "points": [
        {
          "x": 95,
          "y": 217
        },
        {
          "x": 95,
          "y": 212
        }
      ],
      "net": "SHUNT_J1"
    },
    {
      "id": "bbs_w_57",
      "points": [
        {
          "x": 95,
          "y": 223
        },
        {
          "x": 95,
          "y": 228
        }
      ],
      "net": "SHUNT_J2"
    },
    {
      "id": "bbs_w_58",
      "points": [
        {
          "x": 145,
          "y": 217
        },
        {
          "x": 145,
          "y": 212
        }
      ],
      "net": "SHUNT_J2"
    },
    {
      "id": "bbs_w_59",
      "points": [
        {
          "x": 145,
          "y": 223
        },
        {
          "x": 145,
          "y": 228
        }
      ],
      "net": "SHUNT_J3"
    },
    {
      "id": "bbs_w_60",
      "points": [
        {
          "x": 195,
          "y": 217
        },
        {
          "x": 195,
          "y": 212
        }
      ],
      "net": "SHUNT_J3"
    },
    {
      "id": "bbs_w_61",
      "points": [
        {
          "x": 195,
          "y": 223
        },
        {
          "x": 195,
          "y": 228
        }
      ],
      "net": "SHUNT_J4"
    },
    {
      "id": "bbs_w_62",
      "points": [
        {
          "x": 245,
          "y": 217
        },
        {
          "x": 245,
          "y": 212
        }
      ],
      "net": "SHUNT_J4"
    },
    {
      "id": "bbs_w_63",
      "points": [
        {
          "x": 245,
          "y": 223
        },
        {
          "x": 245,
          "y": 228
        }
      ],
      "net": "A0"
    },
    {
      "id": "bbs_w_64",
      "points": [
        {
          "x": 330,
          "y": 102
        },
        {
          "x": 330,
          "y": 97
        }
      ],
      "net": "A0"
    },
    {
      "id": "bbs_w_65",
      "points": [
        {
          "x": 330,
          "y": 108
        },
        {
          "x": 330,
          "y": 113
        }
      ],
      "net": "GND"
    },
    {
      "id": "bbs_w_66",
      "points": [
        {
          "x": 330,
          "y": 147
        },
        {
          "x": 330,
          "y": 142
        }
      ],
      "net": "A1"
    },
    {
      "id": "bbs_w_67",
      "points": [
        {
          "x": 330,
          "y": 153
        },
        {
          "x": 330,
          "y": 158
        }
      ],
      "net": "GND"
    },
    {
      "id": "bbs_w_68",
      "points": [
        {
          "x": 230,
          "y": 102
        },
        {
          "x": 230,
          "y": 97
        }
      ],
      "net": "V5"
    },
    {
      "id": "bbs_w_69",
      "points": [
        {
          "x": 230,
          "y": 108
        },
        {
          "x": 230,
          "y": 113
        }
      ],
      "net": "GND"
    }
  ],
  "netLabels": [
    {
      "id": "bbs_nl_0",
      "name": "BTN_OK",
      "x": 35,
      "y": 89,
      "owner": "arduino_1",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_1",
      "name": "BTN_CANCEL",
      "x": 35,
      "y": 91,
      "owner": "arduino_1",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_2",
      "name": "BTN_PLUS",
      "x": 35,
      "y": 93,
      "owner": "arduino_1",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_3",
      "name": "BTN_MINUS",
      "x": 35,
      "y": 95,
      "owner": "arduino_1",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_4",
      "name": "HEATPWM",
      "x": 35,
      "y": 103,
      "owner": "arduino_1",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_5",
      "name": "DISTCTRL",
      "x": 35,
      "y": 105,
      "owner": "arduino_1",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_6",
      "name": "I2C_SDA",
      "x": 35,
      "y": 113,
      "owner": "arduino_1",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_7",
      "name": "I2C_SCL",
      "x": 35,
      "y": 115,
      "owner": "arduino_1",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_8",
      "name": "A0",
      "x": 55,
      "y": 85,
      "owner": "arduino_1",
      "anchor": "start"
    },
    {
      "id": "bbs_nl_9",
      "name": "A1",
      "x": 55,
      "y": 87,
      "owner": "arduino_1",
      "anchor": "start"
    },
    {
      "id": "bbs_nl_10",
      "name": "V5",
      "x": 55,
      "y": 97,
      "owner": "arduino_1",
      "anchor": "start"
    },
    {
      "id": "bbs_nl_11",
      "name": "GND",
      "x": 55,
      "y": 103,
      "owner": "arduino_1",
      "anchor": "start"
    },
    {
      "id": "bbs_nl_12",
      "name": "GND",
      "x": 175,
      "y": 49,
      "owner": "lcd_1",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_13",
      "name": "V5",
      "x": 175,
      "y": 51,
      "owner": "lcd_1",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_14",
      "name": "I2C_SDA",
      "x": 195,
      "y": 49,
      "owner": "lcd_1",
      "anchor": "start"
    },
    {
      "id": "bbs_nl_15",
      "name": "I2C_SCL",
      "x": 195,
      "y": 51,
      "owner": "lcd_1",
      "anchor": "start"
    },
    {
      "id": "bbs_nl_16",
      "name": "V12",
      "x": 420,
      "y": 60,
      "owner": "bat_12",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_17",
      "name": "GND",
      "x": 440,
      "y": 60,
      "owner": "bat_12",
      "anchor": "start"
    },
    {
      "id": "bbs_nl_18",
      "name": "GND",
      "x": 100,
      "y": 64,
      "owner": "btn_ok",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_19",
      "name": "GND",
      "x": 100,
      "y": 66,
      "owner": "btn_ok",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_20",
      "name": "BTN_OK",
      "x": 120,
      "y": 64,
      "owner": "btn_ok",
      "anchor": "start"
    },
    {
      "id": "bbs_nl_21",
      "name": "BTN_OK",
      "x": 120,
      "y": 66,
      "owner": "btn_ok",
      "anchor": "start"
    },
    {
      "id": "bbs_nl_22",
      "name": "GND",
      "x": 100,
      "y": 89,
      "owner": "btn_cancel",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_23",
      "name": "GND",
      "x": 100,
      "y": 91,
      "owner": "btn_cancel",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_24",
      "name": "BTN_CANCEL",
      "x": 120,
      "y": 89,
      "owner": "btn_cancel",
      "anchor": "start"
    },
    {
      "id": "bbs_nl_25",
      "name": "BTN_CANCEL",
      "x": 120,
      "y": 91,
      "owner": "btn_cancel",
      "anchor": "start"
    },
    {
      "id": "bbs_nl_26",
      "name": "GND",
      "x": 100,
      "y": 114,
      "owner": "btn_plus",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_27",
      "name": "GND",
      "x": 100,
      "y": 116,
      "owner": "btn_plus",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_28",
      "name": "BTN_PLUS",
      "x": 120,
      "y": 114,
      "owner": "btn_plus",
      "anchor": "start"
    },
    {
      "id": "bbs_nl_29",
      "name": "BTN_PLUS",
      "x": 120,
      "y": 116,
      "owner": "btn_plus",
      "anchor": "start"
    },
    {
      "id": "bbs_nl_30",
      "name": "GND",
      "x": 100,
      "y": 139,
      "owner": "btn_minus",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_31",
      "name": "GND",
      "x": 100,
      "y": 141,
      "owner": "btn_minus",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_32",
      "name": "BTN_MINUS",
      "x": 120,
      "y": 139,
      "owner": "btn_minus",
      "anchor": "start"
    },
    {
      "id": "bbs_nl_33",
      "name": "BTN_MINUS",
      "x": 120,
      "y": 141,
      "owner": "btn_minus",
      "anchor": "start"
    },
    {
      "id": "bbs_nl_34",
      "name": "GND",
      "x": 420,
      "y": 174,
      "owner": "q_heat",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_35",
      "name": "GATE",
      "x": 420,
      "y": 176,
      "owner": "q_heat",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_36",
      "name": "DRAIN",
      "x": 440,
      "y": 175,
      "owner": "q_heat",
      "anchor": "start"
    },
    {
      "id": "bbs_nl_37",
      "name": "HEATPWM",
      "x": 375,
      "y": 167,
      "owner": "r_gate",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_38",
      "name": "GATE",
      "x": 375,
      "y": 183,
      "owner": "r_gate",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_39",
      "name": "GATE",
      "x": 480,
      "y": 167,
      "owner": "r_gpulldown",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_40",
      "name": "GND",
      "x": 480,
      "y": 183,
      "owner": "r_gpulldown",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_41",
      "name": "V12",
      "x": 430,
      "y": 97,
      "owner": "r_bulb_hot1",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_42",
      "name": "HEAT_MID",
      "x": 430,
      "y": 113,
      "owner": "r_bulb_hot1",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_43",
      "name": "HEAT_MID",
      "x": 480,
      "y": 97,
      "owner": "r_bulb_hot2",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_44",
      "name": "DRAIN",
      "x": 480,
      "y": 113,
      "owner": "r_bulb_hot2",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_45",
      "name": "V5",
      "x": 175,
      "y": 104,
      "owner": "pot_lm35",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_46",
      "name": "LM35_SIM",
      "x": 175,
      "y": 106,
      "owner": "pot_lm35",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_47",
      "name": "GND",
      "x": 195,
      "y": 105,
      "owner": "pot_lm35",
      "anchor": "start"
    },
    {
      "id": "bbs_nl_48",
      "name": "LM35_SIM",
      "x": 285,
      "y": 97,
      "owner": "r_lm35_iso_a0",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_49",
      "name": "A0",
      "x": 285,
      "y": 113,
      "owner": "r_lm35_iso_a0",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_50",
      "name": "LM35_SIM",
      "x": 285,
      "y": 142,
      "owner": "r_lm35_iso_a1",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_51",
      "name": "A1",
      "x": 285,
      "y": 158,
      "owner": "r_lm35_iso_a1",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_52",
      "name": "LM35_SIM",
      "x": 185,
      "y": 142,
      "owner": "r_lm35_bias",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_53",
      "name": "GND",
      "x": 185,
      "y": 158,
      "owner": "r_lm35_bias",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_54",
      "name": "DISTCTRL",
      "x": 45,
      "y": 212,
      "owner": "r_dist1",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_55",
      "name": "SHUNT_J1",
      "x": 45,
      "y": 228,
      "owner": "r_dist1",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_56",
      "name": "SHUNT_J1",
      "x": 95,
      "y": 212,
      "owner": "r_dist2",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_57",
      "name": "SHUNT_J2",
      "x": 95,
      "y": 228,
      "owner": "r_dist2",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_58",
      "name": "SHUNT_J2",
      "x": 145,
      "y": 212,
      "owner": "r_dist3",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_59",
      "name": "SHUNT_J3",
      "x": 145,
      "y": 228,
      "owner": "r_dist3",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_60",
      "name": "SHUNT_J3",
      "x": 195,
      "y": 212,
      "owner": "r_dist4",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_61",
      "name": "SHUNT_J4",
      "x": 195,
      "y": 228,
      "owner": "r_dist4",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_62",
      "name": "SHUNT_J4",
      "x": 245,
      "y": 212,
      "owner": "r_dist5",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_63",
      "name": "A0",
      "x": 245,
      "y": 228,
      "owner": "r_dist5",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_64",
      "name": "A0",
      "x": 330,
      "y": 97,
      "owner": "c_a0",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_65",
      "name": "GND",
      "x": 330,
      "y": 113,
      "owner": "c_a0",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_66",
      "name": "A1",
      "x": 330,
      "y": 142,
      "owner": "c_a1",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_67",
      "name": "GND",
      "x": 330,
      "y": 158,
      "owner": "c_a1",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_68",
      "name": "V5",
      "x": 230,
      "y": 97,
      "owner": "c_vcc",
      "anchor": "end"
    },
    {
      "id": "bbs_nl_69",
      "name": "GND",
      "x": 230,
      "y": 113,
      "owner": "c_vcc",
      "anchor": "end"
    }
  ],
  "junctions": [],
  "probes": [],
  "directives": [],
  "analysis": {
    "type": "op"
  },
  "breadboardSync": {
    "sourceHash": "27869:-1658154416",
    "symbolIds": [
      "arduino_1",
      "lcd_1",
      "bat_12",
      "btn_ok",
      "btn_cancel",
      "btn_plus",
      "btn_minus",
      "q_heat",
      "r_gate",
      "r_gpulldown",
      "r_bulb_hot1",
      "r_bulb_hot2",
      "pot_lm35",
      "r_lm35_iso_a0",
      "r_lm35_iso_a1",
      "r_lm35_bias",
      "r_dist1",
      "r_dist2",
      "r_dist3",
      "r_dist4",
      "r_dist5",
      "c_a0",
      "c_a1",
      "c_vcc"
    ],
    "wireIds": [
      "bbs_w_0",
      "bbs_w_1",
      "bbs_w_2",
      "bbs_w_3",
      "bbs_w_4",
      "bbs_w_5",
      "bbs_w_6",
      "bbs_w_7",
      "bbs_w_8",
      "bbs_w_9",
      "bbs_w_10",
      "bbs_w_11",
      "bbs_w_12",
      "bbs_w_13",
      "bbs_w_14",
      "bbs_w_15",
      "bbs_w_16",
      "bbs_w_17",
      "bbs_w_18",
      "bbs_w_19",
      "bbs_w_20",
      "bbs_w_21",
      "bbs_w_22",
      "bbs_w_23",
      "bbs_w_24",
      "bbs_w_25",
      "bbs_w_26",
      "bbs_w_27",
      "bbs_w_28",
      "bbs_w_29",
      "bbs_w_30",
      "bbs_w_31",
      "bbs_w_32",
      "bbs_w_33",
      "bbs_w_34",
      "bbs_w_35",
      "bbs_w_36",
      "bbs_w_37",
      "bbs_w_38",
      "bbs_w_39",
      "bbs_w_40",
      "bbs_w_41",
      "bbs_w_42",
      "bbs_w_43",
      "bbs_w_44",
      "bbs_w_45",
      "bbs_w_46",
      "bbs_w_47",
      "bbs_w_48",
      "bbs_w_49",
      "bbs_w_50",
      "bbs_w_51",
      "bbs_w_52",
      "bbs_w_53",
      "bbs_w_54",
      "bbs_w_55",
      "bbs_w_56",
      "bbs_w_57",
      "bbs_w_58",
      "bbs_w_59",
      "bbs_w_60",
      "bbs_w_61",
      "bbs_w_62",
      "bbs_w_63",
      "bbs_w_64",
      "bbs_w_65",
      "bbs_w_66",
      "bbs_w_67",
      "bbs_w_68",
      "bbs_w_69"
    ],
    "netLabelIds": [
      "bbs_nl_0",
      "bbs_nl_1",
      "bbs_nl_2",
      "bbs_nl_3",
      "bbs_nl_4",
      "bbs_nl_5",
      "bbs_nl_6",
      "bbs_nl_7",
      "bbs_nl_8",
      "bbs_nl_9",
      "bbs_nl_10",
      "bbs_nl_11",
      "bbs_nl_12",
      "bbs_nl_13",
      "bbs_nl_14",
      "bbs_nl_15",
      "bbs_nl_16",
      "bbs_nl_17",
      "bbs_nl_18",
      "bbs_nl_19",
      "bbs_nl_20",
      "bbs_nl_21",
      "bbs_nl_22",
      "bbs_nl_23",
      "bbs_nl_24",
      "bbs_nl_25",
      "bbs_nl_26",
      "bbs_nl_27",
      "bbs_nl_28",
      "bbs_nl_29",
      "bbs_nl_30",
      "bbs_nl_31",
      "bbs_nl_32",
      "bbs_nl_33",
      "bbs_nl_34",
      "bbs_nl_35",
      "bbs_nl_36",
      "bbs_nl_37",
      "bbs_nl_38",
      "bbs_nl_39",
      "bbs_nl_40",
      "bbs_nl_41",
      "bbs_nl_42",
      "bbs_nl_43",
      "bbs_nl_44",
      "bbs_nl_45",
      "bbs_nl_46",
      "bbs_nl_47",
      "bbs_nl_48",
      "bbs_nl_49",
      "bbs_nl_50",
      "bbs_nl_51",
      "bbs_nl_52",
      "bbs_nl_53",
      "bbs_nl_54",
      "bbs_nl_55",
      "bbs_nl_56",
      "bbs_nl_57",
      "bbs_nl_58",
      "bbs_nl_59",
      "bbs_nl_60",
      "bbs_nl_61",
      "bbs_nl_62",
      "bbs_nl_63",
      "bbs_nl_64",
      "bbs_nl_65",
      "bbs_nl_66",
      "bbs_nl_67",
      "bbs_nl_68",
      "bbs_nl_69"
    ]
  }
}