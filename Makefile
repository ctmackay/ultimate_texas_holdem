# Usage:
# make        # compile all binary
# make clean  # remove ALL binaries and objects

CC = g++
CFLAGS = -Wall -g -MMD -MP --std=c++17
TARGET = main
OBJFILES = main.o game.o strategy.o  card.o eval.o players.o random_util.o \
			round_state.o round.o omp.o
all: $(TARGET)
 
# Targets needed to bring the executable up to date
main: $(OBJFILES)
	$(CC) $(CFLAGS) -o sim $(OBJFILES)

main.o: main.cpp game.h strategy.h
	$(CC) $(CFLAGS) -c main.cpp

game.o: game.cpp game.h players.h  round.h card.h
	$(CC) $(CFLAGS) -c game.cpp

players.o: players.cpp players.h round_state.h card.h strategy.h
	$(CC) $(CFLAGS) -c players.cpp

card.o: card.cpp random_util.h
	$(CC) $(CFLAGS) -c card.cpp

round_state.o: round_state.cpp round_state.h
	$(CC) $(CFLAGS) -c round_state.cpp

strategy.o: strategy.cpp strategy.h card.h eval.h
	$(CC) $(CFLAGS) -c strategy.cpp

eval.o: eval.cpp eval.h card.h OMPEval/omp/HandEvaluator.h
	$(CC) $(CFLAGS) -c eval.cpp

round.o: round.cpp round.h round_state.h players.h eval.h card.h
	$(CC) $(CFLAGS) -c round.cpp

random_util.o: random_util.cpp random_util.h
	$(CC) $(CFLAGS) -c random_util.cpp

omp.o: OMPEval/omp/HandEvaluator.cpp OMPEval/omp/HandEvaluator.h 
	$(CC) $(CFLAGS) -c OMPEval/omp/HandEvaluator.cpp -o omp.o
	
clean:
	rm main.o sim
 


.PHONY: test
test: settlement_test
	./settlement_test

settlement_test: tests/settlement_test.cpp settlement.h eval.o card.o strategy.o random_util.o omp.o
	$(CC) $(CFLAGS) -o $@ $(filter %.cpp %.o,$^)

-include $(OBJFILES:.o=.d)
