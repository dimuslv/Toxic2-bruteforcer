playerState updateAndCheckFate(playerState p, int inp, bool &lost, bool &won) {
	//if (p.state != DUCK) {
		updateWith(p, inp);
		
		lost = hasLost(p);
		if (!lost) won = hasWon(p);
		
		/*if (p.state == DUCK) {
			update(p);
		}
	} else {
		lost = hasLost(p);
		won = hasWon(p);
		
		if (inp == 0) {
			p.state = STAND;
		} else if (inp == 4) {
			updateWith(p, 4);
		} else {
			lost = true;
		}
	}*/
	
	return p;
}

playerState updateWithFull(playerState p, int inp) {
	bool a;
	return updateAndCheckFate(p, inp, a, a);
}

void printSolution(ull p2ci, int e) {
	string ans = "";
	string letters[] = {"n", "a", "d", "w", "s"};
	bool broken = false;
	
	playerState endP = uncompressState(p2ci/e);
	ull pci = compressState(uncompressRelative(states[p2ci]/e, endP)) * e + (states[p2ci] % e);
	
	playerState temp, temp2;
	
	for (ull tci = pci, t2ci = p2ci; tci != 0;) {
		temp = uncompressState(tci / e);
		temp2 = uncompressState(t2ci / e);
		
		for (int k = 0; k < 6; k++) {
			if (k == 5) {
				ans = "f" + ans;
				broken = true;
				break;
			}
			
			if (compressState(updateWithFull(temp, k)) == t2ci / e) {
				ans = letters[k] + ans;
				break;
			}
		}
		
		if (states[tci] == 0) break;
		
		t2ci = tci;
		tci = compressState(uncompressRelative(states[tci] / e, temp)) * e + states[tci] % e;
	}
	
	print << solutionLine(ans, temp, endP);
	
	if (broken) {
		string rec = "";
		for (ull t3ci = p2ci; t3ci != 0;) {
			playerState temp3 = uncompressState(t3ci / e);
			stringstream info;
			info << stateInfoLine(temp3);
			info << t3ci << '\n';
			rec = info.str() + rec;
			
			if (states[t3ci] == 0) break;
			
			t3ci = compressState(uncompressRelative(states[t3ci] / e, temp3)) * e + states[t3ci] % e;
		}
		print << rec;
	}
}

void printMinInputTimeSolution(ull p2ci) {
	printSolution(p2ci, 4);
}

void printMinTimeSolution(ull p2ci) {
	printSolution(p2ci, 1);
}

int curFPs, minFPs;

void frameMinInputTime(playerState &p, int oldInp, int inp, vector<ull> &next, bool didntCheckAll) {
	if (inp >= 3 && p.state != STAND && p.state != WALK && p.state != DUCK) {
		return;
	}
	
	bool lost, won;
	playerState p2 = updateAndCheckFate(p, inp, lost, won);
	
	if (lost) {
		return;
	}
	
	ull p2c = compressState(p2);
	
	if (advancedMinInput) {
		if (compressState(p) == p2c) {
			if (didntCheckAll)
				for (int i = 0; i < 5; i++) {
					if (i == inp) continue;
					frameMinInputTime(p, oldInp, i, next, false);
				}
			return;
		}
	}
	
	ull p2ci = p2c * 4;
	
	if (inp < 3) {
		p2ci += inp;
	}
	
	/*uint*/ull pci = compressRelative(p, p2) * 4 + oldInp;
	
	if (won) {
		if (states.count(p2ci)) return;
		states[p2ci] = pci;
		if (minFPs == -1) {
			minFPs = curFPs;
		}
		
		printMinInputTimeSolution(p2ci);
		return;
	}
	
	if (!states.count(p2ci)) {
		states[p2ci] = pci;
		next.push_back(p2ci);
	}
	
	if (advancedMinInput && (p.state == JUMP || p.state == FALL) && (p2.state == WALK || p2.state == STAND)) {
		if (!states.count(p2c * 4 + 3)) {
			states[p2c * 4 + 3] = pci;
			next.push_back(p2c * 4 + 3);
		}
		if (p.state == JUMP) {
			for (int i = 0; i < 3; i++) {
				if (!states.count(p2c * 4 + i)) {
					states[p2c * 4 + i] = pci;
					next.push_back(p2c * 4 + i);
				}
			}
		}
	} else if (p.state == DUCK && p2.state == STAND) {
		for (int i = 1; i < 4; i++) {
			if (!states.count(p2c * 4 + i)) {
				states[p2c * 4 + i] = pci;
				next.push_back(p2c * 4 + i);
			}
		}
	}
}

void bruteforceMinInputTime() {
	vector<playerState> startStates;
	getStartStates(startStates);
	
	vector<ull> border, newBorder;
	vector<int> ends, newEnds;
	
	for (int i = 0; i < startStates.size(); i++) {
		states[compressState(startStates[i]) * 4] = 0;
		border.push_back(compressState(startStates[i]) * 4);
	}
	
	ends.push_back(border.size());
	
	curFPs = 0;
	minFPs = -1;
	
	auto startTime = std::chrono::steady_clock::now();
	
	while (!border.empty()) {
		print << "Border size: " << border.size() << ", FPs: " << curFPs << '\n';
		
		for (int i = 0; true; i++) {
			if (i < ends.size()) {
				for (int j = ((i > 0)? ends[i-1] : 0); j < ends[i]; j++) {
					playerState p = uncompressState(border[j] / 4);
					int oldInp = border[j] % 4;
					
					for (int k = 0; k < 5; k++) {
						frameMinInputTime(p, oldInp, k, newBorder, false);
					}
				}
			}
			
			if (i > 0) {
				for (int j = ((i > 1)? newEnds[i-2] : 0); j < newEnds[i-1]; j++) {
					playerState p = uncompressState(newBorder[j] / 4);
					int oldInp = newBorder[j] % 4;
					
					if (p.vy == -16) {
						for (int k = 0; k < 3; k++) {
							frameMinInputTime(p, oldInp, k, newBorder, false);
						}
					} else if (p.state == DUCK) {
						frameMinInputTime(p, oldInp, 4, newBorder, true);
					} else if (oldInp == 3) {
						frameMinInputTime(p, oldInp, 3, newBorder, false);
						frameMinInputTime(p, oldInp, 4, newBorder, false);
					} else {
						frameMinInputTime(p, oldInp, oldInp, newBorder, true);
					}
				}
				
				if (i + 1 >= ends.size() && newEnds[i-1] == newBorder.size()) {
					break;
				}
			}
			
			newEnds.push_back(newBorder.size());
		}
		
		swap(border, newBorder);
		swap(ends, newEnds);
		newBorder.clear();
		newEnds.clear();
		
		curFPs++;
		
		if (deviationFromPerfection != -1 && minFPs != -1 && curFPs > minFPs + deviationFromPerfection) {
			break;
		}
	}
	
	auto endTime = std::chrono::steady_clock::now();
	
	print << "Elapsed: " << (duration_cast<std::chrono::seconds>(endTime - startTime)).count() << " seconds\n";
	print << "State map size: " << states.size() << '\n';
	
	states.clear();
}
