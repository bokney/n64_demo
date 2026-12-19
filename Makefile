.PHONY: all example-hello-world framework-smoke framework-diagnostics feedback feedback-n64 test clean

all: example-hello-world

example-hello-world:
	$(MAKE) -C examples/hello-world

framework-smoke:
	$(MAKE) -C examples/framework-smoke run

framework-diagnostics:
	$(MAKE) -C examples/framework-diagnostics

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
