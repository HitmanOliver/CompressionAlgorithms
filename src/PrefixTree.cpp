#include "PrefixTree.hpp"
#include <cmath>

using namespace std;


int64_t CalcAllFreqSum(TCharFreqArr& arr, int left, int right) {
    int64_t sum = 0;
	for (int i = left; i <= right; i++) {
		sum += arr[i].freq;
	}
	return sum;
};

int CalcMidIndex(TCharFreqArr& arr, int left, int right, int64_t sum) {
	int64_t leftSum = static_cast<int64_t>(arr[left].freq);
	for (int i = left + 1; i <= right - 1; i++) {
		int64_t rightSum = sum - leftSum;
		int64_t nextRightSum = rightSum - arr[i].freq;
		int64_t nextLeftSum = leftSum + arr[i].freq;
		if (abs(leftSum-rightSum) <= abs(nextLeftSum-nextRightSum)) return i - 1;
		leftSum += arr[i].freq;
	}
	return right - 1;
};

void BuildSFPrefixTree(PrefixTree& root, TCharFreqArr& arr, int left, int right) {
	if (left > right) return;
	if (left == right) {
		root = new Node{arr[left].symbCode};	
		return;
	} 
	int64_t sum = CalcAllFreqSum(arr, left, right);
	int mid = CalcMidIndex(arr, left, right, sum);
	
	root = new Node(); 

	BuildSFPrefixTree(root -> left, arr, left, mid);
	BuildSFPrefixTree(root -> right, arr, mid + 1, right);
};

void DeleteSFPrefixTree(PrefixTree& root) {
	if (root == nullptr) return;
	DeleteSFPrefixTree(root -> left);
	DeleteSFPrefixTree(root -> right);
	delete root;
	root = nullptr;
}
