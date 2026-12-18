.PHONY: all example-hello-world framework-smoke feedback test clean

all: example-hello-world

example-hello-world:
	$(MAKE) -C examples/hello-world

framework-smoke:
	$(MAKE) -C examples/framework-smoke run

feedback:
	@echo "=== framework feedback ==="
	@$(MAKE) test
	@$(MAKE) framework-smoke
	@echo "feedback: PASS"

test:
	$(MAKE) -C tests test

clean:
	$(MAKE) -C examples/hello-world clean
	$(MAKE) -C tests clean
