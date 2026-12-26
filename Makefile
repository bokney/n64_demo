.PHONY: all example-hello-world framework-smoke framework-diagnostics feedback feedback-n64 test clean

all: example-hello-world

example-hello-world:
	cd examples/hello-world && libdragon make

framework-smoke:
	$(MAKE) -C examples/framework-smoke run

framework-diagnostics:
	cd examples/framework-diagnostics && libdragon make

feedback:
	@echo "=== framework feedback ==="
	@$(MAKE) test
	@$(MAKE) framework-smoke
	@echo "feedback: PASS"

feedback-n64:
	./harness/n64-feedback n64

test:
	$(MAKE) -C tests test

clean:
	$(MAKE) -C examples/hello-world clean
	$(MAKE) -C tests clean
