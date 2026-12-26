# rows of the main menu: name, help, action, state (see apps/m13_menu.c)
R=[
 ('Scan channels','Red = stop, number = skip this channel',0x9c,0),
 ('Scan speed','Normal is slower, but hears weak signals',0x43,1),
 ('Undo skips','Scans the channels you skipped again',0x40,0),
 ('Range scan','Search a whole band for signals',0x04,0),
 ('Spectrum scope','1-6 = width, 7 = hide, 0 = tune, * = save',0x42,0),
 ('Nearby catcher','Reads the frequency of a radio close by',0x08,0),
 ('Full watch','Guards A, B and two extra channels',0x05,0),
 ('Signal log','Everything heard, also from before',0x07,0),
 ('Frequency search','The factory search, for a radio close by',0x9d,0),
 ('P2000','Fire, ambulance and police pagers (NL)',23,0),
 ('VFO / channels','Type 145*5 and OK, or use channels',0x9f,4),
 ('Switch A / B','Choose which one you talk on',0x92,5),
 ('Transmit power','Low saves battery, high reaches further',0x8a,6),
 ('Reverse',"Repeater channels only: hear the input",0x97,7),
 ('Monitor','Hear weak signals. Any key stops it',0x85,0),
 ('FM radio','Broadcast. Opens after the signal stops',0x87,0),
 ('Sideband','Hear SSB: CB 27 MHz and ham',0x03,0),
 ('Morse','Turns Morse code into text',0x06,0),
 ('DTMF dial','Send tones, like a phone keypad',0x98,0),
 ('Back to base','Saves a spot and shows the way back',0x47,9),
 ('Sun compass','Which way to walk, using the sun',0x0f,9),
 ('My position','GPS coordinates and compass',0xab,9),
 ('Signal finder','Find a transmitter on foot',0x02,0),
 ('SOS beacon','Sends SOS + position in Morse, for help',24,0),
 ('SOS light','Screen flashes SOS. Any key stops it',0x45,0),
 ('Signal finder','1 = 121.5 MHz, 2 = 406 MHz beacon',0x02,0),
 ('Back to base','Saves a spot and shows the way back',0x47,9),
 ('Alarm','Loud alarm. Red stops it',0x83,8),
 ('Colours','Normal, night or daylight',0xff,0),
 ('Dark mode','Screen and LED off, sound stays on',0x49,2),
 ('Signal meter',"Also shows strength when it's quiet",0x41,3),
 ('Lock keys','Prevents pressing keys by accident',0x82,0),
]
def blob():
    o=b""
    for n,h,a,s in R:
        assert len(n)<20 and len(h)<42,(n,h); o+=n.encode().ljust(20,b"\0")+h.encode().ljust(42,b"\0")+bytes([a,s])
    return o
