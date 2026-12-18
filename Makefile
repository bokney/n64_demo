.PHONY: all example-hello-world test clean

all: example-hello-world

example-hello-world:
	$(MAKE) -C examples/hello-world

test:
	$(MAKE) -C tests test

clean:
	$(MAKE) -C examples/hello-world clean
	$(MAKE) -C tests clean
