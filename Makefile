.PHONY: all clean

all:
		@echo "Building all subdirectories..."
		@for dir in support game player server ; do \
        $(MAKE) -C $$dir; \
    done

clean:
		@echo "Cleaning all subdirectories..."
		@for dir in support game player server; do \
        $(MAKE) -C $$dir clean; \
    done

