#include <iostream>
#include <array>
#include <vector>
#include <deque>
#include <list>
#include <forward_list>

#include <set>
#include <map>
#include <unordered_set>
#include <unordered_map>

#include <stack>
#include <queue>

#include <Windows.h>

///
#include <tuple>
#include <variant>
#include <vector>
#include <any>

#include <numeric>
#include <string>

using namespace std;

//void PrintByType(const auto &e)  // c++20
template <class T>
void PrintByType(T& e) //auto e)
{
	if (const int* p = get_if<int>(&e))  // 초기화 구문이 포함된 if문. C++17
		cout << *p << endl;

	// 객체가 현재 보유하고 있는 값의 실제 자료형에 맞춰 지정된 함수를 실행하는 함수
	visit([](auto value) {  // C++17

		using T = decay_t<decltype(value)>;

		if constexpr (is_same_v<T, int>)  // 컴파일 시간에 계산될 수 있는 상수 또는 함수를 선언. C++11
		{
			cout << "정수 연산: "
				<< value << " + 20 = "
				<< value + 20 << endl;
		}
		else if constexpr (is_same_v<T, double>)
		{
			cout << "실수 연산: "
				<< value << " * 2.0 = "
				<< value * 2.0 << endl;
		}
		else if constexpr (is_same_v<T, string>)
		{
			cout << "문자열 연결: "
				<< value + " World!" << endl;
		}

		}, e);
}

// 반복문에서 반복자 사용 형태
void TypesOfIteratorBasedLoops()
{
	array<int, 5> arr;
	iota(arr.begin(), arr.end(), 10);  //10: 증감의 시작값

	// 1. 원소를 값으로 복사. 범위기반 for문 
	for (int ele : arr)
		cout << ele << ' ';
	cout << endl;

	// 2. 원소를 상수 참조. 범위기반 for문 
	for (const int& ele : arr)
		cout << ele << ' ';
	cout << endl;

	// 3. const_iterator 사용
	/*for (array<int, 3>::const_iterator it = arr.begin();
		it != arr.end(); ++it)  //error */
	for (decltype(arr)::const_iterator it = arr.begin(); // 표현식이나 변수의 타입을 컴파일 타임에 알아내서, 그 타입 자리에 쓸 수 있게 해주는 키워드 (C++11부터)
		it != arr.end(); ++it)
		cout << *it << ' ';
	cout << endl;

	// 4. iterator 사용
	/*for (array<int, 3>::iterator it = arr.begin();
		it != arr.end(); ++it)   //error */
	for (decltype(arr)::iterator it = arr.begin();
		it != arr.end(); ++it)
		cout << *it << ' ';
	cout << endl;

	// 5. auto 사용
	for (auto it = arr.begin(); it != arr.end(); ++it)
		cout << *it << ' ';
	cout << endl;
}

////////////
int main()
{
	SetConsoleOutputCP(CP_UTF8);  // utf-8 한글 등 콘솔 출력.  #include <Windows.h>

	// =========================================
	// 1. 시퀀스 컨테이너 (Sequence Containers)
	// =========================================

	// 1-1. array : 고정 크기 배열
	array<int, 3> a = { 10, 20, 30 };

	cout << "[array]" << endl;

	// 수정
	a[1] = 25;

	// 출력		
	// 1. 범위기반 for문 (기존 for문)
	//for (int n : a)
	for (const int& n : a)
		cout << n << " ";
	cout << endl;

	// 2. 반복자 기반 for문 
	//for (auto it = a.begin(); it != a.end(); ++it)
	//for (array<int, 3>::iterator it = a.begin(); it != a.end(); ++it)
	//for (array<int, 3>::const_iterator it = a.begin(); 
	//		it != a.end(); 
	//			++it) // 반복자가 가리키는 원소를 수정 않을 경우
		for (array<int, 3>::const_iterator it = a.cbegin();
			it != a.cend();
			++it) // 가독성. 의도
		cout << *it << " ";

	cout << endl;
	/////////

	// array는 크기가 고정되어 삽입 및 삭제 불가능
	cout << "array는 삽입 및 삭제 불가능" << endl;
	cout << endl;

	// 1-2. vector : 동적 배열
	vector<int> v = { 10, 20, 30 };

	// 삽입
	v.push_back(40);
	v.insert(v.begin() + 1, 15);

	// 출력
	cout << "[vector]" << endl;
	//for (int n : v)
	for (vector<int>::iterator  it = v.begin(); it != v.end(); ++it)
		//cout << n << " ";
		cout << *it << " ";
	cout << endl;

	// 삭제
	v.erase(v.begin() + 1);
	v.pop_back();

	cout << "삭제 후: ";
	for (int n : v)
		cout << n << " ";
	cout << endl << endl;


	// 1-3. deque : 양쪽 끝에서 삽입 및 삭제
	deque<int> d = { 10, 20, 30 };

	// 삽입
	d.push_front(5);
	d.push_back(40);

	// 출력
	cout << "[deque]" << endl;
	for (int n : d)
		cout << n << " ";
	cout << endl;

	// 삭제
	d.pop_front();
	d.pop_back();

	cout << "삭제 후: ";
	for (int n : d)
		cout << n << " ";
	cout << endl << endl;

	d.insert(d.begin() + 1, 15);
	for (int n : d)
		cout << n << " ";
	cout << endl << endl;

	// 1-4. list : 양방향 연결 리스트
	list<int> l = { 10, 20, 30 };

	// 삽입
	l.push_front(5);
	l.push_back(40);
	l.insert(next(l.begin(), 2), 15);

	// 출력
	cout << "[list]" << endl;
	/*for (int e : l)
		cout << e << " ";
	for (auto e : l)
		cout << e << " ";*/
	for (auto it=l.begin(); it != l.end(); ++it)
		cout << *it << " ";
	cout << endl;

	// 삭제
	l.pop_front();
	l.pop_back();
	l.remove(20);  //값이 20인 모든 요소를 삭제

	cout << "삭제 후: ";
	for (int n : l)
		cout << n << " ";
	cout << endl;

	//auto& l2 = l.begin();
	//복사되는 것은 반복자 객체이지, 컨테이너 내부의 요소가 아님 
	auto		l2 = l.begin();
	l.remove(*next(l2));  //same as next(l2, 1)
	cout << *l2 << endl;             // 10
	cout << *next(l2) << endl;       // 30

	// 1-5. forward_list : 단방향 연결 리스트
	forward_list<int>	fl = { 10, 20, 30 };
	//backward_list<int>	fl = { 10, 20, 30 };

	// 삽입
	fl.push_front(5);
	//fl.push_back(5);
	fl.insert_after(fl.begin(), 15);

	// 출력
	cout << "[forward_list]" << endl;
	for (int n : fl)
		cout << n << " ";
	cout << endl;

	// 삭제
	fl.pop_front();
	fl.remove(20);  //20인 모든 요소를 삭제 

	cout << "삭제 후: ";
	for (int n : fl)
		cout << n << " ";
	cout << endl << endl;


	// =========================================
	// 2. 연관 컨테이너 (Associative Containers)
	// =========================================

	// 2-1. set : 중복 불가, 자동 정렬
	set<int> s = { 30, 10, 20 };

	// 삽입
	s.insert(40);
	s.insert(20);  // 중복이므로 삽입되지 않음

	// 출력
	cout << "[set]" << endl;
	for (int n : s)
		cout << n << " ";
	cout << endl;

	// 삭제
	s.erase(20);

	cout << "삭제 후: ";
	for (int n : s)
		cout << n << " ";
	cout << endl << endl;


	// 2-2. multiset : 중복 허용, 자동 정렬
	multiset<int> ms = { 30, 10, 20 };

	// 삽입
	ms.insert(20);
	ms.insert(40);

	// 출력
	cout << "[multiset]" << endl;
	for (int n : ms)
		cout << n << " ";
	cout << endl;

	// 삭제 : 해당 값의 모든 요소 삭제
	ms.erase(20);

	cout << "삭제 후: ";
	for (int n : ms)
		cout << n << " ";
	cout << endl << endl;


	// 2-3. map : Key-Value, Key 중복 불가
	map<string, int> m;  //like dictionary

	// 삽입
	m["Kim"] = 100;
	m["Lee"] = 90;
	m.insert({ "Park", 85 });

	// 출력
	cout << "[map]" << endl;
	/*for (map<string, int>::const_iterator   it = m.begin(); 
					it != m.end(); 
						++it)
		cout << (*it).first << " : " << (*it).second << endl;*/
	for (const auto& [key, value] : m)  //Structured binding. cpp 17
		cout << key << " : " << value << endl;

	// 삭제
	m.erase("Lee");

	cout << "삭제 후:" << endl;
	for (const auto& [key, value] : m)
		cout << key << " : " << value << endl;
	cout << endl;


	// 2-4. multimap : Key 중복 허용
	multimap<string, int> mm;

	// 삽입
	mm.insert({ "Kim", 100 });
	mm.insert({ "Lee", 90 });
	mm.insert({ "Kim", 95 });

	// 출력
	cout << "[multimap]" << endl;
	for (const auto& [key, value] : mm)
		cout << key << " : " << value << endl;

	// 삭제 : 해당 Key의 모든 요소 삭제
	mm.erase("Kim");

	cout << "삭제 후:" << endl;
	for (const auto& [key, value] : mm)
		cout << key << " : " << value << endl;
	cout << endl;


	// =========================================
	// 3. 비정렬 연관 컨테이너
	//    (Unordered Associative Containers)
	// =========================================

	// 3-1. unordered_set
	unordered_set<int> us = { 30, 10, 20 };

	// 삽입
	us.insert(40);
	us.insert(20);  // 중복 불가

	// 출력
	cout << "[unordered_set]" << endl;
	for (int n : us)
		cout << n << " ";
	cout << endl;

	// 삭제
	us.erase(20);

	cout << "삭제 후: ";
	for (int n : us)
		cout << n << " ";
	cout << endl << endl;


	// 3-2. unordered_multiset
	unordered_multiset<int> ums = { 30, 10, 20 };

	// 삽입
	ums.insert(20);
	ums.insert(40);

	// 출력
	cout << "[unordered_multiset]" << endl;
	for (int n : ums)
		cout << n << " ";
	cout << endl;

	// 삭제 : 해당 값의 모든 요소 삭제
	ums.erase(20);

	cout << "삭제 후: ";
	for (int n : ums)
		cout << n << " ";
	cout << endl << endl;


	// 3-3. unordered_map
	unordered_map<string, int> um;

	// 삽입
	um["Kim"] = 100;
	um["Lee"] = 90;
	um.insert({ "Park", 85 });

	// 출력
	cout << "[unordered_map]" << endl;
	for (const auto& [key, value] : um)
		cout << key << " : " << value << endl;

	// 삭제
	um.erase("Lee");

	cout << "삭제 후:" << endl;
	for (const auto& [key, value] : um)
		cout << key << " : " << value << endl;
	cout << endl;


	// 3-4. unordered_multimap
	unordered_multimap<string, int> umm;

	// 삽입
	umm.insert({ "Kim", 100 });
	umm.insert({ "Lee", 90 });
	umm.insert({ "Kim", 95 });

	// 출력
	cout << "[unordered_multimap]" << endl;
	for (const auto& [key, value] : umm)
		cout << key << " : " << value << endl;

	// 삭제
	umm.erase("Kim");

	cout << "삭제 후:" << endl;
	for (const auto& [key, value] : umm)
		cout << key << " : " << value << endl;
	cout << endl;


// =========================================
// 4. 컨테이너 어댑터 (Container Adapters)
// =========================================

// 4-1. stack : LIFO
stack<int> st;

// 삽입
st.push(10);
st.push(20);
st.push(30);

// 출력 및 삭제
cout << "[stack]" << endl;
while (!st.empty())
{
	cout << st.top() << " ";
	st.pop();
}
cout << endl << endl;


// 4-2. queue : FIFO
queue<int> q;

// 삽입
q.push(10);
q.push(20);
q.push(30);

// 출력 및 삭제
cout << "[queue]" << endl;
while (!q.empty())
{
	cout << q.front() << " ";
	q.pop();
}
cout << endl << endl;


// 4-3. priority_queue : 우선순위 큐
// priority_queue<int> pq; 
// same as, priority_queue<int, vector<int>, less<int>>
// 원소의 타입 | 원소들을 실제로 담을 내부 공간 | 우선순위 비교 기준(정렬 순서)

priority_queue<int, vector<int>, greater<int>> pq;

// 삽입
pq.push(10);
pq.push(30);
pq.push(20);

// 출력 및 삭제
cout << "[priority_queue]" << endl;
while (!pq.empty())
{
	cout << pq.top() << " ";
	pq.pop();
}
cout << endl << endl;


// =========================================
// 5. 여러 타입을 저장하는 컨테이너 
// =========================================

// tuple
tuple<int, string, double> t1 = { 10, "Kim", 3.14 };
cout << "[tuple]" << endl;
cout << get<0>(t1) << ' ';  // 키가 아닌 인덱스(0, 1, 2, ...)로 요소에 접근 
cout << get<1>(t1) << endl;  

cout << endl;

// tuple: 여러 타입/순서대로
vector<tuple<int, string, double>> tuples;
tuples.push_back({ 10, "Kim", 3.14 });

// variant: 여러 타입/종류만 명시. C++17
// 삽입시 타입 순서 무관. 꺼낼때는 타입을 명시해야 함 
vector<variant<int, double, string>> vv;
vv.push_back(10);
vv.push_back(3.14);
vv.push_back("Hello");

cout << "[variant]" << endl;
for (auto it = vv.begin(); it != vv.end(); ++it)
{
	cout << "index: " << (*it).index() << endl;
	PrintByType(*it);
	cout << endl;
}

cout << endl;

// any: 임의의 여러 타입. C++17
// 삽입시 타입 순서 무관. 꺼낼때는 타입을 정해야 함
vector<any> va; 
va.push_back(10);
va.push_back(3.14);
va.push_back(string("Hello"));

// 모든 원소의 타입을 순서대로 알고있다면,
cout << "[any]" << endl;
cout << "int: " << any_cast<int>(va[0]) << endl; //형변환 해야함
cout << "double: " << any_cast<double>(va[1]) << endl;
cout << "string: " << any_cast<string>(va[2]) << endl;

cout << endl;

/// 임의 타입의 원소를 출력하는 방법
//// if-else 이용
cout << "[if-else] " << endl;
for (const auto& e : va)
{	
	if (e.type() == typeid(int))	
		cout << "int: " << any_cast<int>(e) << endl;
	else if (e.type() == typeid(double))	
		cout << "double: " << any_cast<double>(e) << endl;
	else if (e.type() == typeid(string))	
		cout << "string: " << any_cast<string>(e) << endl;
}

cout << endl;

//// any_cast 이용
cout << "[any_cast] " << endl;
for (const auto& e : va) 
{	
	// any_cast<T>(&e): 형변환 실패 시 => nullptr 반환 (not halt).
		// => 아래 구문으로 처리 충분
	// any_cast<T>(e) : 형변환 실패 시  => bad_any_cast 예외 발생
		// => 아래 구문으로 처리 불충분 => try-catch 구문으로 처리해야함 
	if (auto p = any_cast<int>(&e))	 
		cout << "int: " << *p << endl;
	else if (auto p = any_cast<double>(&e)) 
		cout << "double: " << *p << endl;
	else if (auto p = any_cast<string>(&e)) 
		cout << "string: " << *p << endl;

	// 임의 타입 원소의 값을 비교해보자.
	// if/switch statement with initializer.  C++17
	if (auto p = any_cast<string>(&e); p && (*p) == "Hello")
		cout << *p;
}

cout << endl;

TypesOfIteratorBasedLoops();

return 0;
}
