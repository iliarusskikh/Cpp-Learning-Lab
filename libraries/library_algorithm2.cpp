// pip install cppman for manuals
// example: cppman -h
#include <algorithm>
#include <cctype>   // std::toupper
#include <cmath>
#include <functional> // std::greater
#include <iostream>
#include <iterator>
#include <list>
#include <numeric>  // std::iota
#include <random>   // std::mt19937, std::random_device
#include <string>
#include <vector>

// Nested functions aren't allowed in standard C++, so f() goes outside main()
int f() {
    static int i = 0;
    return i++;
}

int main() {
    // std::transform
    std::vector<int> vecs = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    std::sort(vecs.begin(), vecs.end(), [](int a, int b) { return std::abs(a) < std::abs(b); });
    std::transform(vecs.begin(), vecs.end(), vecs.begin(), [](int n) { return n * n; });

    // std::merge
    std::vector<int> a = {1, 3, 5, 7};
    std::vector<int> b = {2, 4, 6};
    std::vector<int> result;
    std::merge(a.begin(), a.end(), b.begin(), b.end(), std::back_inserter(result));

    // std::unique
    std::vector<int> v = {1, 2, 2, 3, 3, 1, 4, 4};
    std::sort(v.begin(), v.end());
    v.erase(std::unique(v.begin(), v.end()), v.end());

    for (int n : result) {
        std::cout << n << ' ';
    }
    std::cout << "\nunique: ";
    for (int n : v) {
        std::cout << n << ' ';
    }
    std::cout << '\n';

    // std::find
    std::vector<int> w = {1, 2, 3, 3, 7, 8, 9, 4, 5, 6, 7, 8, 9, 10};
    auto it = std::find(w.cbegin(), w.cend(), 7); // const iterator, we aren't modifying
    if (it != w.cend())
        std::cout << *it << '\n';

    auto is_even = [](int i) { return i % 2 == 0; };
    auto it2 = std::find_if(v.begin(), v.end(), is_even);

    std::vector<int> seq{2, 3, 3};
    auto res = std::search(w.begin(), w.end(), seq.begin(), seq.end());

    // adjacent elements find
    auto res2 = std::adjacent_find(w.begin(), w.end()); // 3
    auto dis = std::distance(w.begin(), res2);

    // std::mismatch
    std::vector<int> w2 = {1, 2, 3, 3, 7, 8, 9, 4, 5, 6, 7, 8, 9, 10};
    std::vector<int> w3 = {1, 2, 4, 3, 7, 8, 9, 4, 5, 6, 7, 8, 9, 10};

    auto res3 = std::mismatch(w2.begin(), w2.end(), w3.begin()); // returns pair of first mismatched iterators
    if (res3.first == w2.end()) {
        // no mismatch found
    } else {
        std::cout << *res3.first << " != " << *res3.second << '\n';
    }

    // std::equal
    bool res4 = std::equal(w2.begin(), w2.end(), w3.begin());
    // example for strings
    std::string str1 = "Hello";
    std::string str2 = "HELLO";
    bool res5 = std::equal(str1.begin(), str1.end(), str2.begin(), str2.end(),
                           [](unsigned char i, unsigned char j) { return std::toupper(i) == std::toupper(j); });

    // std::lexicographical_compare - returns true if one range is lexicographically less than another
    std::string s1 = "apple";
    std::string s2 = "microsoft";
    bool res6 = std::lexicographical_compare(s1.begin(), s1.end(), s2.begin(), s2.end());

    // std::all_of, any_of, none_of
    std::vector<int> w4 = {1, 2, 4, 3, 7, 8, 9, 4, 5, 6, 7, 8, 9, 10};
    bool all_pos = std::all_of(w4.begin(), w4.end(), [](int i) { return i > 0; });
    bool any_gt8 = std::any_of(w4.begin(), w4.end(), [](int i) { return i > 8; });
    bool none_lt1 = std::none_of(w4.begin(), w4.end(), [](int i) { return i < 1; });

    // std::count, count_if
    auto cnt4 = std::count(w4.begin(), w4.end(), 4); // counts 4s
    auto cnt_ge4 = std::count_if(w4.begin(), w4.end(), [](int elem) { return elem >= 4; }); // counts >= 4

    // std::copy, copy_if, copy_n (copies only n elements)
    std::vector<int> from_vec(10);
    std::iota(from_vec.begin(), from_vec.end(), 0);
    std::vector<int> to_vec;
    std::copy(from_vec.begin(), from_vec.end(), std::back_inserter(to_vec));

    std::string s3 = "Hello my World";
    std::string s4;
    std::copy_if(s3.begin(), s3.end(), std::back_inserter(s4), [](char c) { return c >= 'A' && c <= 'Z'; }); // uppercase
    std::copy_n(s3.begin() + 5, s3.length() - 5, std::back_inserter(s4));

    // std::fill, fill_n
    std::vector<int> ints(100); // size 100 (reserve() leaves size at 0!)
    std::fill(ints.begin(), ints.end(), 100); // sets all values to 100
    std::fill_n(ints.begin(), 3, 22); // fills first 3 values with 22

    // std::generate and generate_n
    std::vector<int> ints2(10); // size 10
    std::generate(ints2.begin(), ints2.end(), f);
    std::generate(ints2.begin(), ints2.end(), [n = 0]() mutable { return n++; }); // mutable to make n writable

    // std::reverse, reverse_copy
    std::reverse(begin(ints2), end(ints2));
    std::reverse_copy(begin(ints2), end(ints2), begin(ints));

    // std::remove, remove_if, remove_copy
    using DataType = std::vector<int>;
    DataType collection{1, 4, 6, 7, 4, 3, 6, 7, 2};
    // pushes matching elements towards the end of the vector
    auto newEnd = std::remove(begin(collection), end(collection), 2);
    // now perform actual removal of the elements
    collection.erase(newEnd, end(collection));

    // std::sample
    std::vector<int> units{1, 4, 6, 32, -1, 3, 7};
    std::vector<int> out;
    std::sample(begin(units), end(units),
                std::back_inserter(out),
                3,
                std::mt19937{std::random_device{}()}); // 3 random ints

    // std::rotate
    std::vector<int> rot{1, 4, 6, 32, -1, 3, 7};
    std::rotate(rot.begin(), rot.begin() + 2, rot.end()); // 6,32,-1,3,7,1,4 -> shifts left by 2
    std::rotate(rot.begin(), rot.begin() + 2, rot.end() - 1); // skip last element

    // std::shuffle
    std::random_device rd;
    std::mt19937 gen(rd());
    std::vector<int> shuf{1, 2, 3, 4, 5, 6, 8};
    std::shuffle(shuf.begin(), shuf.end(), gen);

    // std::unique
    std::vector<int> un{1, 2, 3, 3, 4, 5, 6, 11, 21, 123, 4, 5, 6, 8};
    auto last = std::unique(un.begin(), un.end());
    un.erase(last, un.end());

    // std::transform
    std::vector<int> ou;
    std::transform(un.begin(), un.end(), std::back_inserter(ou), [](int x) { return x * x; });

    // std::partition, std::is_partitioned
    std::vector<int> vv{1, 3, 5, 7};
    std::vector<int> vb{1, 7, 4, 3}; // false
    auto predicate = [](int i) { return i < 4; };

    // use this to check before applying partition
    auto vv_test = std::is_partitioned(vv.begin(), vv.end(), predicate); // true
    auto vb_test = std::is_partitioned(vb.begin(), vb.end(), predicate); // false

    // swapping elements to satisfy the condition
    auto it6 = std::partition(vb.begin(), vb.end(), predicate);

    // std::partition_point, partition_copy
    std::vector<int> vn{1, 7, 4, 3}; // false
    // returns the first point that does not satisfy the condition
    auto point = std::partition_point(vn.begin(), vn.end(), predicate);
    std::vector<int> left;
    std::vector<int> right;
    std::partition_copy(vn.begin(), vn.end(), std::back_inserter(left), std::back_inserter(right), predicate);

    // std::sort - sorts a range; stable_sort - preserves relative order of equal elements
    std::vector<int> c{1, 2, 7, 4, 2, -2, 5};
    std::sort(c.begin(), c.end(), std::greater<int>());

    // std::is_sorted, is_sorted_until
    // Note: static_assert only works on constexpr values, use regular assert or bool for std::vector
    bool sorted_desc = std::is_sorted(c.begin(), c.end(), std::greater<int>());
    auto it9 = std::is_sorted_until(c.begin(), c.end(), std::greater<int>());

    // std::nth_element & std::partial_sort
    std::vector<int> nth{1, 2, 7, 145, 765, 1, 455, 4, 2, -2, 5};
    auto med = nth.begin() + nth.size() / 2;
    std::nth_element(nth.begin(), med, nth.end());

    std::vector<int> scores{1, 2, 7, 145, 765, 1, 455, 4, 2, -2, 5};
    auto top3_end = scores.begin() + 3;
    std::partial_sort(scores.begin(), top3_end, scores.end(), std::greater<int>());

    std::cout << "Top 3 scores: ";
    for (auto score_it = scores.begin(); score_it != top3_end; ++score_it) {
        std::cout << *score_it << " ";
    }
    std::cout << '\n'; // 765 455 145

    // std::inplace_merge, std::merge :: collections have to be sorted
    std::vector<int> v1{1, 2, 4, 7, 13, 55, 91};
    std::vector<int> v2{6, 12, 88, 3, 53, -21, 51};
    std::vector<int> ress;
    if (!std::is_sorted(v1.begin(), v1.end())) {
        std::sort(begin(v1), end(v1));
    }
    if (!std::is_sorted(v2.begin(), v2.end())) {
        std::sort(begin(v2), end(v2));
    }
    std::merge(v1.begin(), v1.end(), v2.begin(), v2.end(), std::back_inserter(ress));

    
    //lower_bound = iter to first element not less than the given value, upper_bound - iter to first element greater than the given value, binary_search
    std::vector<int> exam {6,2,5,6,2,5,3,3,1,7,4};
    std::sort(exam.begin(), exam.end());
    auto found = std::binary_search(exam.begin(), exam.end(),7);
    auto lower = std::lower_bound(exam.begin(), exam.end(), 3);
    
    
    //ON SORTED RANGES
    //std::includes
    std::vector<int> vvv{1,3,5,7,9}; //has to be sorted
    std::vector<int> vvv2{5,7}; //has to be sorted
    auto resss = std::includes(vvv.begin(), vvv.end(), vvv2.begin(). vvv2.end());
    
    
    //std::set_union, set_intersection; v1:55, v2:5 ->5 
    //std::set_intersection: Keeps only elements present in both sorted ranges.
    std::vector<int> union_outt, merge_out,inter_out;
    std::set_union(vvv.begin(),vvv.end(),vvv2.begin(),vvv2.end(),std::back_inserter(outt));
    
    std::set_intersection(vvv.begin(),vvv.end(),vvv2.begin(),vvv2.end(),std::back_inserter(inter_out));
    //std::merge: Combines two sorted ranges without deduplicating overlapping elements: v1:55, v2:5 -> 555
    
    
    //std::set_difference, set_symmetric_difference VEC1 - VEC2
    std::vector<int> vvv3{1,3,5,7,9}; //has to be sorted
    std::vector<int> vvv4{10,11}; //has to be sorted
    std::vector<int> diff, symdiff;
    std::set_difference(vvv3.begin(),vvv3.end(),vvv4.begin(),vvv4.end(),std::back_inserter(diff));//1,3,5,7,9
    std::set_symmetric_difference(vvv3.begin(),vvv3.end(),vvv4.begin(),vvv4.end(),std::back_inserter(diff));//1,3,5,7,9,10,11 union-like
    
    
    //std::make_heap, pop_heap, sort_heap 
    std::vector<int> hp{4,12,1,3,5,7,9};
    std::make_heap(hp.begin(), hp.end());
    while(!hp.empty()){
        auto elem = hp.front();
        std::pop_heap(hp.begin(), hp.end()); //removes element and adds to the end;
        hp.pop_back(); //actual removal
    }
    std::sort_heap(hp.begin(), hp.end());

    
    //std::min, max
    std::cout << std::max({6,2,2,77,2,556,32}) << '\n';
    //using custom comparator
    std::string s1 = "apple";
    std::string s2 = "banana";
    auto longest = std::max(s1, s2, [](const std::string& x, const std::string& y) {
        return x.size() < y.size();
    });
    
    
    //std::min_element, max_element
    std::vector<int> q{1,2,5,6,7,8,-2,12};
    auto minimum = std::min_element(q.begin(), q.end()); //returns iterator *minimum
    
    
    //std::minmax, minmax element
    std::pair<int,int> s1 = std::minmax(7,3);
    std::pair<int,int> s2 = std::minmax(3,7);
    std::pair<int,int> s3 = std::minmax({3,7,13,5,66,323,53,12,4,6,9}); //initialiser list

    std::cout << s1.first << '\n'; //first element always min
    std::cout << s2.first << '\n'; // second element always max
    std::cout << s1.second << '\n';
    std::cout << s1.second << '\n';
    auto qqq = std::minmax_element(q.begin(), q.end());
    
    
    //std::clamp
    int vaal = 256;
    std::cout << std::clamp(vaal, 0 ,255) <<'\n'; // applies vaal to this range -> outputs 255; vaal is not modified
    
    
    return 0;
}
