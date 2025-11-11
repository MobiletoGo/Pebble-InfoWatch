all:
	pebble build

install:        all
	pebble install --phone 192.168.8.102
	pebble logs

clean:
	pebble clean
