gcc_flags= -g -lm -pthread -O3 -Wall -Wextra -pedantic

# EXE = gillespie_piston3D
# EXE = 3DDavid
EXE = gillespie_piston
# EXE=period_gillespie
# EXE=boltzmann
# EXE=find_transient
# EXE=bruss_piston
# EXE=period_deterministic

SRC=$(EXE).cpp

run: $(EXE)
	./$(EXE)
	# python analyse_gil.py
	# python period_analyse.py
	# python scatter.py


$(EXE): $(SRC)
		g++ $(gcc_flags) $< -o $@

clean:
	rm -rf $(EXE)

# deter:

