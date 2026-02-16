.PHONY: build clean

CFLAGS = -Wall -Wextra
exec = tube_client_sileye_lamine_guisse tube_serveur_sileye_lamine_guisse

build: $(exec)

tube_client_sileye_lamine_guisse: tube_client_sileye_lamine_guisse.c
	gcc $(CFLAGS) -o $@ $^ -pthread

tube_serveur_sileye_lamine_guisse: tube_serveur_sileye_lamine_guisse.c
	gcc $(CFLAGS) -o $@ $^ -pthread

clean:
	rm -f $(exec) archive_clients tube_client tube_serveur

