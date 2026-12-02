
DEBUG?=0
TRACE?=0

ifeq ($(DEBUG),1)
	CXXFLAGS = -Wall -DDEBUG
else
	CXXFLAGS = -Wall
endif

ifeq ($(TRACE),1)
	CXXFLAGS += -DTRACING_ON=1
endif

include ../../version_detection.mk

ifeq ($(GNUC_CPP0X), 1)
    CXXFLAGS += -std=c++0x
endif

ifneq ($(DEBUG),1)
	OPTFLAGS += -O3
else
	CXXFLAGS += 
endif

CXXFLAGS += -I$(CUDA_INSTALL_PATH)/include
CXXFLAGS += -I. -I./src -I./ext/headers -I./ext/fmt/include -DFMT_HEADER_ONLY=1

OPTFLAGS += -g3 -fPIC
OPTFLAGS += -DCUDART_VERSION=$(CUDART_VERSION)

CPP = g++ $(SNOW)
OEXT = o

OUTPUT_DIR=$(SIM_OBJ_FILES_DIR)/dramsim3

VPATH = ./src
DRAMSIM3_SRCS = bankstate.cc channel_state.cc command_queue.cc common.cc configuration.cc controller.cc dram_system.cc hmc.cc refresh.cc simple_stats.cc timing.cc memory_system.cc dramsim3_wrapper.cc

SRCS = $(DRAMSIM3_SRCS)

ifeq ($(THERMAL),1)
SRCS += thermal.cc
CSRCS += thermal_solver.c sp_ienv.c
CXXFLAGS += -DTHERMAL
endif

# SRCS = $(shell ls *.cc) $(DRAMSIM3_SRCS)

EXCLUDES = 

CSRCS = $(filter-out $(EXCLUDES), $(SRCS))

OBJS = $(CSRCS:%.cc=$(OUTPUT_DIR)/%.$(OEXT))

all: $(OBJS)
 
$(OUTPUT_DIR)/Makefile.makedepend: depend

depend:
	@mkdir -p $(OUTPUT_DIR)
	touch $(OUTPUT_DIR)/Makefile.makedepend
	makedepend -f$(OUTPUT_DIR)/Makefile.makedepend -p$(OUTPUT_DIR)/ $(CSRCS) 2> /dev/null

$(OUTPUT_DIR)/%.$(OEXT): %.cc
	@mkdir -p $(OUTPUT_DIR)
	$(CPP) $(OPTFLAGS) $(CXXFLAGS) $(POWER_FLAGS) -o $(OUTPUT_DIR)/$*.$(OEXT) -c $<

clean:
	rm -f *.o core *~ *.a 
	rm -f Makefile.makedepend Makefile.makedepend.bak

# $(OUTPUT_DIR)/dram_sched.$(OEXT): $(OUTPUT_DIR)/../cuda-sim/ptx.tab.h

# $(OUTPUT_DIR)/../cuda-sim/ptx.tab.h:
# 	make -C ../cuda-sim/ $(OUTPUT_DIR)/../cuda-sim/ptx.tab.c

include $(OUTPUT_DIR)/Makefile.makedepend
