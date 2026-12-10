string stateInfoLine(const playerState &p) {
	stringstream result;
	result << "x: " << p._x << ", ";
	result << "y: " << p._y << ", ";
	result << "vx: " << p.vx << ", ";
	result << "vy: " << p.vy << ", ";
	result << "state: " << p.state << ", ";
	result << "dir: " << p.dir << ", ";
	result << "wc: " << p.wall_count << '\n';
	return result.str();
}

bool hasLostCustom(const playerState &p);

bool hasLost(const playerState &p) {
	return (p._x < 12 || p._x >= level_width - 12 || p._y > level_height - 64 || p._y < 46 || hasLostCustom(p));
}

bool hasWon(const playerState &p);

void updateWith(playerState &p, int inp) {
	switch (inp) {
		case 0:
			break;
		case 1:
			p.DIR_PRESSED = LEFT;
			break;
		case 2:
			p.DIR_PRESSED = RIGHT;
			break;
		case 3:
			p.UP_PRESSED = true;
			break;
		case 4:
			p.DOWN_PRESSED = true;
			break;
	}
	
	p.update();
}

playerState updateWithSep(playerState p, int inp) {
	updateWith(p, inp);
	return p;
}

bool skipInput(playerState &p, int &inp) {
	switch (p.state) {
		case JUMP:
		case FALL:
		case WALL:
			if (inp == 3) {
				inp = 4;
				return true;
			}
			break;
		case DUCK:
			if (inp == 1) {
				inp = 4;
			}
			break;
	}
	
	return false;
}

string solutionLine(string inputs, const playerState &startP, const playerState &endP);

void getStartStates(vector<playerState> &startStates);

#ifndef DO_VISUALIZATION
	void savedVisit(const playerState &p) {}
	void borderVisit(const playerState &p) {}
	void winVisit(const playerState &p) {}
	void updateVisualization() {}
	void windowUpdate() {}
#endif

int curtime, mintime;

class MinTimeBF {
	public:
	
	void addStartState(ull cState) {
		states[cState] = 0;
	}
	
	void prepareNewBorderPass() {}
	
	void prepareStateData(int i, int newBorderSize, vector<playerState> &startStates, playerState &p) {}
	
	bool hasBeenTo(ull cState) {
		return states.count(cState);
	}
	
	void insert(ull cState, ull prevCState) {
		savedVisit(uncompressState(cState));
		//states[cState] = compressRelative(uncompressState(prevCState), uncompressState(cState));
		states[cState] = prevCState;
	}
	
	void insertWeak(ull cState, ull prevCState) {
		insert(cState, prevCState);
	}
	
	void setLastInput(int inp, playerState &p2) {}
	
	void printSolution(ull cState) {
		string ans = "";
		const string letters[] = {"n", "a", "d", "w", "s"};
		bool broken = false;
		
		playerState endP = uncompressState(cState);
		playerState p = endP; 

		for (ull pc = states[cState], p2c = cState; pc != 0; p2c = pc, pc = states[pc]) {
			p = uncompressState(pc);
			
			for (int k = 0; k < 6; k++) {
				if (k == 5) {
					ans = "f" + ans;
					broken = true;
					break;
				}
				
				if (compressState(updateWithSep(p, k)) == p2c) {
					ans = letters[k] + ans;
					break;
				}
			}
		}
		
		print << solutionLine(ans, p, endP);
		
		if (broken) {
			string rec = "";
			for (ull pc = cState; pc != 0; pc = states[pc]) {
				stringstream info;
				info << stateInfoLine(uncompressState(pc));
				info << pc << '\n';
				rec = info.str() + rec;
			}
			print << rec;
		}
	}
	
	void manageBorderPush() {}
	
	int getContainerSize() {
		return states.size();
	}
	
	void clearContainer() {
		states.clear();
	}
};

constexpr bool equalLength = true;

constexpr int inputCount = 5;

class MinTimeHollowBF {
	protected:
	
	cQueue inputs = cQueue(inputCount);
	vector<char> currentInputs;	
	vQueue<short> commonParts;
	vQueue<short> lengths;
	vector<int> startStateRegions/*(startStates.size())*/;
	int nextStartStateRegion = 0;
	bool remember;
	playerState curStartState;
	short curCommonPart;
	short newCommonPart;
	short curLength;
	
	void manageHollowStartState() {
		commonParts.push(0);
		if (!equalLength) lengths.push(0);
		startStateRegions.push_back(nextStartStateRegion++);
	}
	
	public:
	
	void addStartState(ull cState) {
		been.insert(cState);
		manageHollowStartState();
	}
	
	void prepareNewBorderPass() {
		startStateRegions.resize(nextStartStateRegion);
		nextStartStateRegion = 0;
		
		newCommonPart = SHRT_MAX;
		
		curBeen.clear();
		remember = curtime % rememberPeriod == 0;
	}
	
	void prepareStateData(int i, int newBorderSize, vector<playerState> &startStates, playerState &p) {
		curCommonPart = commonParts.pop();
		curLength = equalLength? curtime : lengths.pop();
		
		currentInputs.resize(curCommonPart);
		
		for (int k = curCommonPart; k < curLength; k++) {
			currentInputs.push_back(inputs.pop());
		}
		
		newCommonPart = min(newCommonPart, curCommonPart);
		
		while (nextStartStateRegion < startStateRegions.size() && i == startStateRegions[nextStartStateRegion]) {
			startStateRegions[nextStartStateRegion++] = newBorderSize;
		}
		curStartState = startStates[nextStartStateRegion - 1];
	}
	
	bool hasBeenTo(ull cState) {
		return been.count(cState) || (!remember && curBeen.count(cState));
	}
	
	void insert(ull cState, ull prevCState) {
		savedVisit(uncompressState(cState));
		been.insert(cState);
	}
	
	void insertWeak(ull cState, ull prevCState) {
		if (remember) {
			insert(cState, prevCState);
		} else {
			curBeen.insert(cState);
		}
	}
	
	void setLastInput(int inp, playerState &p2) {
		currentInputs.resize(curLength);
		currentInputs.push_back(inp);
	}
	
	void printHollowSolution(const playerState &startP, const playerState &endP, vector<char> &inputs) {
		stringstream ans;
		string letters[] = {"n", "a", "d", "w", "s"};
		
		for (char c : inputs) {
			ans << letters[c];
		}
		
		print << solutionLine(ans.str(), startP, endP);
	}
	
	void printSolution(ull cState) {
		printHollowSolution(curStartState, uncompressState(cState), currentInputs);
	}
	
	void manageBorderPush() {
		commonParts.push(newCommonPart);
		if (!equalLength) lengths.push(currentInputs.size());
		
		for (int k = newCommonPart; k < currentInputs.size(); k++) {
			inputs.push(currentInputs.at(k));
		}
		
		newCommonPart = curLength;
	}
	
	int getContainerSize() {
		return been.size();
	}
	
	void clearContainer() {
		been.clear();
		curBeen.clear();
	}
};

class MinTimeOptimizerBF: public MinTimeHollowBF {
	protected:
	vQueue<us> borderInfo;
	us initValue = USHRT_MAX;
	us minValue = maxValue;
	us incomingInfo;
	
	public:
	
	MinTimeOptimizerBF() {}
	
	MinTimeOptimizerBF(us init) {
		initValue = init;
	}
	
	void addStartState(ull cState) {
		shortMap[cState] = initValue;
		borderInfo.push(initValue);
		manageHollowStartState();
	}
	
	void prepareNewBorderPass() {
		startStateRegions.resize(nextStartStateRegion);
		nextStartStateRegion = 0;
		
		newCommonPart = SHRT_MAX;
		
		curShortMap.clear();
		remember = curtime % rememberPeriod == 0;
	}
	
	void prepareStateData(int i, int newBorderSize, vector<playerState> &startStates, playerState &p) {
		MinTimeHollowBF::prepareStateData(i, newBorderSize, startStates, p);
		
		p.metaData = borderInfo.pop();
	}
	
	void setLastInput(int inp, playerState &p2) {
		MinTimeHollowBF::setLastInput(inp, p2);
		
		incomingInfo = p2.metaData;
	}
	
	bool hasBeenTo(ull cState) {
		// We're depending on the fact that updated info gets inserted in shortMap no matter what
		// if there already was info there, as there's no memory downside, though there
		// might be performance downside of accessing a larger map...
		
		if (shortMap.count(cState)) {
			return shortMap[cState] <= incomingInfo;
		}
		
		return !remember && curShortMap.count(cState) && curShortMap[cState] <= incomingInfo;
	}
	
	void printSolution(ull cState) {
		if (valueDescent && incomingInfo > minValue) {
			return;
		}
		
		playerState p2 = uncompressState(cState);
		p2.metaData = incomingInfo;
		printHollowSolution(curStartState, p2, currentInputs);
		
		if (incomingInfo < minValue) {
			minValue = incomingInfo;
		}
	}
	
	void insert(ull cState, ull prevCState) {
		savedVisit(uncompressState(cState));
		shortMap[cState] = incomingInfo;
	}
	
	void insertWeak(ull cState, ull prevCState) {
		if (remember || shortMap.count(cState)) {
			insert(cState, prevCState);
		} else {
			curShortMap[cState] = incomingInfo;
		}
	}
	
	void manageBorderPush() {
		MinTimeHollowBF::manageBorderPush();
		
		borderInfo.push(incomingInfo);
	}
	
	int getContainerSize() {
		return shortMap.size();
	}
	
	void clearContainer() {
		shortMap.clear();
		curShortMap.clear();
	}
};

class SpectralBF: public MinTimeOptimizerBF {
	us sourceFPs;
	bool sourceInputs[5];
	us incomingFPs;
	us incomingInputs;
	playerState p;
	
	public:
	
	SpectralBF() : MinTimeOptimizerBF(15) {}
	
	us getFPs(us info) {
		return info >> 4;
	}

	us getInputs(us info) {
		return info & 15;
	}
	
	void prepareStateData(int i, int newBorderSize, vector<playerState> &startStates, playerState &pI) {
		MinTimeHollowBF::prepareStateData(i, newBorderSize, startStates, pI);
		
		p = pI;
		us sourceInfo = borderInfo.pop();
		sourceFPs = getFPs(sourceInfo);
		for (char i = 0; i < 4; i++) {
			sourceInputs[i] = sourceInfo & (1 << i);
		}
		sourceInputs[4] = sourceInfo & (1 << 3);
		
		// The bit that's used to show that we've been holding down also signifies that we've
		// been holding up, as that's useful in other states, but when ducking, we don't want
		// that! So as an exception, we set the boolean for whether we've been holding up
		// false for duck state.
		if (p.state == DUCK) {
			sourceInputs[3] = false;
		}
	}
	
	void setLastInput(int inp, playerState &p2) {
		MinTimeHollowBF::setLastInput(inp, p2);
		
		incomingFPs = sourceFPs;
		
		if (!sourceInputs[inp]) {
			incomingFPs++;
		}
		
		incomingInputs = 1 << min(inp, 3);
		if (p2.vy == -16) {
			incomingInputs = 15;
		} else if (advancedMinInput && (p.state == JUMP || p.state == FALL || p.state == WALL) && (p2.state == WALK || p2.state == STAND)) {
			if (p.state == JUMP) {
				incomingInputs = 15;
			} else {
				incomingInputs |= 1 << 3;
			}
		} else if (p.state == DUCK && p2.state == STAND) {
			incomingInputs = 15;
		}
	}
	
	bool hasBeenTo(ull cState) {
		if (valueDescent && incomingFPs > minValue) {
			return true;
		}
		
		incomingInfo = incomingInputs | (incomingFPs << 4);
		
		us destInfo;
		
		// This one used to be broken, now it isn't! (I hope)
		if (shortMap.count(cState)) {
			destInfo = shortMap[cState];
		} else if (!remember && curShortMap.count(cState)) {
			destInfo = curShortMap[cState];
		} else {
			return false;
		}
		
		us destFPs = getFPs(destInfo);
		us destInputs = getInputs(destInfo);
		
		if (destFPs < incomingFPs) {
			return true;
		}
		
		if (destFPs > incomingFPs) {
			return false;
		}
		
		incomingInfo |= destInputs;
		
		if (incomingInputs & ~destInputs) {
			return false;
		}
		
		if (advancedMinInput && compressState(p) == cState && destInputs != 15) {
			incomingInfo |= 15;
			return false;
		}
		
		return true;
	}
	
	void printSolution(ull cState) {
		playerState p2 = uncompressState(cState);
		p2.metaData = incomingFPs;
		printHollowSolution(curStartState, p2, currentInputs);
		
		if (incomingFPs < minValue) {
			minValue = incomingFPs;
		}
	}
};

template <class C> void bruteforce() {
	C bf;
	
	vector<playerState> startStates;
	getStartStates(startStates);
	
	vQueue<ull> border;
	
	for (int i = 0; i < startStates.size(); i++) {
		borderVisit(startStates[i]);
		savedVisit(startStates[i]);
		border.push(compressState(startStates[i]));
		bf.addStartState(compressState(startStates[i]));
	}
	
	auto startTime = std::chrono::steady_clock::now();
	
	for (curtime = 0, mintime = -1; border.size > 0 &&
		(deviationFromPerfection == -1 || mintime == -1 || curtime <= mintime + deviationFromPerfection);
		curtime++) {
		
		updateVisualization();
		print << "Border size: " << border.size << ", time: " << curtime << '\n';
		//file.flush();
		
		bf.prepareNewBorderPass();
		
		int borderSize = border.size;
		for (int i = 0; i < borderSize; i++) {
			playerState p = uncompressState(border.pop());
			
			bf.prepareStateData(i, border.size - (borderSize - i) + 1, startStates, p);
			
			for (int j = 0; j < 5; j++) {
				if (skipInput(p, j)) {
					continue;
				}
				
				playerState p2 = updateWithSep(p, j);
				
				if (hasLost(p2)) {
					continue;
				}
				
				bf.setLastInput(j, p2);
				
				ull p2c = compressState(p2);
				if (bf.hasBeenTo(p2c)) continue;
				
				bool won = hasWon(p2);
				
				if (won) {
					winVisit(p2);
					bf.insert(p2c, compressState(p));
					if (mintime == -1) {
						mintime = curtime;
					}
					bf.printSolution(p2c);
				} else {
					bf.insertWeak(p2c, compressState(p));
				}
				
				if (!won || !terminateOnWin) {
					borderVisit(p2);
					border.push(p2c);
					bf.manageBorderPush();
				}
			}
		}
	}
	
	auto endTime = std::chrono::steady_clock::now();
	
	updateVisualization();
	
	print << "Elapsed: " << (duration_cast<std::chrono::seconds>(endTime - startTime)).count() << " seconds\n";
	print << "State container size: " << bf.getContainerSize() << '\n';
	
	file.flush();
	
	bf.clearContainer();
}
