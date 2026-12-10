#include <iostream>
using std::cout;
using std::ostream;
#include <fstream>
using std::ofstream;
#include <sstream>
using std::stringstream;
#include <vector>
using std::vector;
#include <map>
#include <set>
#include <chrono>
#include <array>
using std::array;
#include <atomic>
using std::atomic_flag;
#include <thread>
using std::jthread;
using std::stop_token;
#include <bitset>
using std::bitset;
#include <type_traits>
using std::conditional;
#include <tuple>
using std::tuple;

#include <cmath>
#include <cstring>

using std::string;
using std::to_string;
using std::initializer_list;
using std::min;
using std::max;
using std::abs;

typedef unsigned long long ull;
typedef unsigned long uint;
typedef unsigned short us;
typedef unsigned char uc;

#ifdef USE_BOOST
	#include "boost/unordered/unordered_flat_set.hpp"
	#include "boost/unordered/unordered_flat_map.hpp"
#endif

template <class T> using set =
#ifdef USE_BOOST
	boost::unordered_flat_set<T>;
#else
	std::set<T>;
#endif

template <class T1, class T2> using map =
#ifdef USE_BOOST
	boost::unordered_flat_map<T1, T2>;
#else
	std::map<T1, T2>;
#endif

#define arraySize(arr) (sizeof(arr) / sizeof(*(arr)))

template <typename T> void setIfGreater(T &var, const T &val) {
	if (val > var) {
		var = val;
	}
}

constexpr uint divUp(const uint &a, const uint &b) {
	return (a + b - 1) / b;
}

ofstream file;

class Printer {} print;

const Printer &operator<<(const Printer &p, const auto &value) {
	cout << value;
	file << value;
	return p;
}

template <typename T> class Half {
	public:
	
	T twiceValue = 0;
	
	constexpr Half() {}
	constexpr Half(T whole) : twiceValue(whole * 2) {}
	
	constexpr Half &operator+=(const Half &rhs) {
		twiceValue += rhs.twiceValue;
		return *this;
	}

	constexpr Half &operator-=(const Half &rhs) {
		twiceValue -= rhs.twiceValue;
		return *this;
	}

	constexpr Half &operator*=(const T &rhs) {
		twiceValue *= rhs;
		return *this;
	}

	constexpr Half &operator/=(const T &rhs) {
		twiceValue /= rhs;
		return *this;
	}
	
	friend constexpr Half operator+(Half lhs, const Half &rhs) {
		return lhs += rhs;
	}

	friend constexpr Half operator-(Half lhs, const Half &rhs) {
		return lhs -= rhs;
	}
	
	friend constexpr Half operator-(Half rhs) {
		return 0 - rhs;
	}

	friend constexpr Half operator*(Half lhs, const T &rhs) {
		return lhs *= rhs;
	}

	friend constexpr Half operator*(const T &lhs, Half rhs) {
		return rhs * lhs;
	}
	
	friend constexpr bool operator==(const Half&, const Half&) = default;
	friend constexpr auto operator<=>(const Half&, const Half&) = default;
	
	friend ostream &operator<<(ostream &output, const Half &value) {
		return output << (value.twiceValue / 2.0);
	}
	
	constexpr T truncate() const {
		return twiceValue / 2;
	}
	
	constexpr T round() const {
		return (twiceValue + (twiceValue & 1)) / 2;
	}
	
	constexpr double toDouble() const {
		return twiceValue / 2.0;
	}
	
	friend constexpr Half abs(Half value) {
		value.twiceValue = abs(value.twiceValue);
		return value;
	}
};

typedef Half<int> hint;

consteval hint operator""_5(ull value) {
	hint ret{(int) value};
	ret.twiceValue++;
	return ret;
}

constexpr hint div2(int value) {
	hint ret;
	ret.twiceValue = value;
	return ret;
}

template <int w, int h> struct bitmap : public array<array<bool,h>,w> {
	static constexpr int width = w;
	static constexpr int height = h;
	static constexpr int lastX = w - 1;
	static constexpr int lastY = h - 1;
	
	bool check(int x, int y) const {
		if (x < 0 || x >= width || y < 0 || y >= height) {
			return false;
		}
		
		return array<array<bool,h>,w>::operator[](x)[y];
	}
};

template <class headType, int N> class bigBitsetMap {
	map<headType, uint> internalMap;
	vector<bitset<N>> internalVector;
	
	public:
	
	bool insert(headType head, uint tail) {
		if (internalMap.count(head)) {
			internalVector[internalMap[head]].set(tail);
			return true;
		}
		
		internalVector.push_back({});
		internalVector.back().set(tail);
		return internalMap[head] = internalVector.size() - 1;
	}
	
	bool count(headType head, uint tail) {
		return internalMap.count(head)
			&& internalVector[internalMap[head]][tail];
	}
	
	void clear() {
		internalMap.clear();
		internalVector.clear();
	}
};

template <class headType> class smallBitsetMap {
	map<headType, uint> internalMap;
	
	public:
	
	bool insert(headType head, uint tail) {
		return internalMap[head] |= 1 << tail;
	}
	
	bool count(headType head, uint tail) {
		return internalMap.count(head) && internalMap[head] & (1 << tail);
	}
	
	void clear() {
		internalMap.clear();
	}
};

template <class headType, int N> class bitsetMap:
	public conditional<
		(N > 32),
		bigBitsetMap<headType, N>,
		smallBitsetMap<headType>
	>::type {
};

template <typename T> class vQueue {
	T *arr = new T[8];
	
	int start = 0;
	int end = 0;
	int capacity = 8;
	
	public:
	
	int size = 0;
	
	~vQueue() {
		delete[] arr;
	}
	
	int next(int index) {
		return (index + 1) % capacity;
	}
	
	void checkResize() {
		if (!(size == capacity || capacity > 8 && size < capacity / 4)) {
			return;
		}
		
		int newCapacity;
		if (size == capacity) {
			newCapacity = capacity * 2;
		} else {
			newCapacity = capacity / 2;
		}
		
		T *temp = new T[newCapacity];
		
		if (start < end) {
			memcpy(temp, arr + start, sizeof(T) * size);
		} else {
			memcpy(temp, arr + start, sizeof(T) * (capacity - start));
			memcpy(temp + capacity - start, arr, sizeof(T) * end);
		}
		
		start = 0;
		end = size;
		
		delete[] arr;
		capacity = newCapacity;
		arr = temp;
	}
	
	void push(T value) {
		checkResize();
		
		arr[end] = value;
		end = next(end);
		size++;
	}
	
	T pop() {
		T value = arr[start];
		start = next(start);
		size--;
		
		checkResize();
		
		return value;
	}
	
	T read() {
		return arr[start];
	}
};

class cQueue {
	vQueue<ull> q;
	ull startInd;
	ull endInd;
	ull endValue;
	ull limit;
	
	public:
	
	int r;
	
	cQueue(int gr) {
		r = gr;
		startInd = 1;
		endInd = 1;
		endValue = 0;
		limit = ULLONG_MAX / r;
	}
	
	bool empty() {
		return q.size == 0 && startInd == endInd;
	}
	
	void push(int value) {
		endValue += endInd * value;
		endInd *= r;
		
		if (endInd > limit) {
			q.push(endValue);
			endValue = 0;
			endInd = 1;
		}
	}
	
	int pop() {
		ull startValue = endValue;
		if (q.size != 0) {
			startValue = q.read();
		}
		
		int value = (startValue / startInd) % r;
		startInd *= r;
		
		if (startInd > limit) {
			q.pop();
			startInd = 1;
		}
		
		return value;
	}
};

class cVector {
	vector<ull> v;
	int fitNum;
	ull endInd;
	ull endValue;
	ull limit;
	
	public:
	
	int r;
	
	cVector(int gr) {
		r = gr;
		limit = ULLONG_MAX / r;
		fitNum = 0;
		for (ull i = 1; i <= limit; i *= r) {
			fitNum++;
		}
		endInd = 1;
		endValue = 0;
	}
	
	int at(int ind) {
		ull value = endValue;
		if (ind / fitNum < v.size()) {
			value = v[ind / fitNum];
		}
		for (int i = 0; i < ind % fitNum; i++) {
			value /= r;
		}
		return value % r;
	}
	
	void push(int value) {
		endValue += endInd * value;
		endInd *= r;
		
		if (endInd > limit) {
			v.push_back(endValue);
			endValue = 0;
			endInd = 1;
		}
	}
	
	void resize(int length) {
		if (length / fitNum < v.size()) {
			endValue = v[length / fitNum];
		}
		v.resize(length / fitNum);
		
		endInd = 1;
		for (int i = 0; i < length % fitNum; i++) {
			endInd *= r;
		}
		endValue %= endInd;
	}
};
