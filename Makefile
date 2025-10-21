.PHONY: cipher logging_cipher clean

cipher:
	mkdir -p build
	gcc -Wall -Wextra -Werror -std=c11 -o build/cipher src/cipher.c

logging_cipher:
	mkdir -p build
	gcc -Wall -Wextra -Werror -std=c11 -o build/logging_cipher src/cipher.c src/logger.c

clean:
	rm -rf build program.log
