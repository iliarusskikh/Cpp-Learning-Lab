//pip install cppman for manuals
// example: cppman -h
#include <algorithm>
#include <cmath>
#include <iostream>
#include <iterator>
#include <vector>
#include <numeric> //iota
#include <list>

int main() {
    
    //std::transform
    std::vector<int> vecs = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    std::sort(vecs.begin(), vecs.end(), [](int a, int b) { return std::abs(a) < std::abs(b); });
    std::transform(vecs.begin(), vecs.end(), vecs.begin(), [](int n) { return n * n; });
    
    //std::merge
    std::vector<int> a = {1, 3, 5, 7};
    std::vector<int> b = {2, 4, 6};
    std::vector<int> result;
    std::merge(a.begin(), a.end(), b.begin(), b.end(), std::back_inserter(result));
    
    //std::unique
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
    std::vector<int> w = {1, 2, 3, 3, 7, 8, 9 , 4, 5, 6, 7, 8, 9, 10};
    auto it = std::find(w.cbegin(),w.cend(),7); //const iterator, we dont modidying
    if (it!= w.end())
        std::cout<< *it <<'\n';
    
    auto is_even = [](int i){return i%2==0;}
    auto it2 = std::find_if(v.begin(), v.end(), auto);
    
    std::vector<int> seq{2,3,3};
    auto res = std::search(w.begin(),w.end(), seq.begin(),seq.end());
    
    //adjacent elemnents find
    auto res2 = std::adjacent_find(w.begin(),w.end());// 3
    auto dis = std::distance(w.begin(), res2);
    
    
    // std::mismatch
    std::vector<int> w2 = {1, 2, 3, 3, 7, 8, 9 , 4, 5, 6, 7, 8, 9, 10};
    std::vector<int> w3 = {1, 2, 4, 3, 7, 8, 9 , 4, 5, 6, 7, 8, 9, 10};
    
    auto res3 = std::mismatch(w2.begin(),w2.end(), w3.begin()); //return a first mismatched element it
    if(*res3.first == *res3.second){
        //no mismatch found
    }
    std::cout << res3.first << "!=" << res3.second << '\n';
    
    
    // std::equal
    bool res4 = std::equal(w2.begin(),w2.end(), w3.begin());
    //example for strings
    bool res5 = std::equal(w2.begin(),w2.end(), w3.begin(), w3.end(), [](char i, char j){return toupper(i)==toupper(j)});
    
    
    //std::lexicographical_compare - returns true if one range is lexi.. less than another
    std::string s1 = "apple";
    std::string s2 = "microsoft";
    bool res4 = std::lexicographical_compare(s1.begin(), s1.end(), s2.begin(), s2.end());
    
    
    //std::all_of, any_of, none_of
    std::vector<int> w4 = {1, 2, 4, 3, 7, 8, 9 , 4, 5, 6, 7, 8, 9, 10};
    auto res5 = std::all_of(w4.begin(), w4.end(), [](int i){return i>0});
    res5 = std::any_of(w4.begin(), w4.end(), [](int i){return i>8});
    res5 = std::none_of(w4.begin(), w4.end(), [](int i){return i<1});
    
    
    //std::count, count_if
    res5 = std::count(w4.begin(), w4.end(),4); //counts 4
    res5 = std::count_if(w4.begin(), w4.end(),[](int elem){return elem>=4}); //counts >4
    
    
    //std::copy copy_if ; copy_n(copies only n elements
    std::vector<int> from_vec(10);
    std::iota(from_vec.begin(), from_vec.end(), 0);
    std::vector<int> to_vec;
    std::copy(from_vec.begin(), from_vec.end(), std::back_inserter(to_vec));
    
    std::string s3 = "Hello my World";
    std::string s4;
    std::copy_if(s3.begin(), s3.end(), std::back_inserter(s4), [](char c){return c>64 && c>91;}) //upper case
    std::copy_n(s3.begin()+5, s3.end(), std::back_inserter(s4), s3.length()-5);
    
    
    //std::fill fill_n
    std::vector<int> ints;
    ints.reserve(100);
    std::fill(ints.begin(), ints.end(), 100); //same values set
    std::fill_n(ints.begin(), 3, 22); // fills first 3 values with 22
    
    
    //std::generate and generate_n
    
    int f(){
        static int i=0;
        return i++;
    }
    std::vector<int> ints2(10);//need to explicitly reserve
    std::generate(ints2.begin(),ints2.end(),f);
    std::generate(ints2.begin(),ints2.end(),[n=0]()mutable {return n++;});// mutable to set N as writable, captured by copy
    
    
    //std::reverse reverse_copy
    std::reverse(begin(ints2),end(ints2));
    std::reverse_copy(begin(ints2),end(ints2),begin(ints));
    
    
    //std::remove remove_if remove_copy
    using DataType = std::vector<int>;
    DataType collection{1,4,6,7,4,3,6,7,2};
    //pushes towards the end of the vector
    auto newEnd = std::remove(begin(collection), end(collection), 2);
    //now perform actual removal of the elements
    collection.erase(newEnd, end(collection));
    
    
    //std::sample
    std::vector<int> units{1,4,6,32,-1,3,7};
    std::vector<int> out;
    std::sample(begin(units),end(units),
                std::back_inserter(out),
                3,
                std::mt19937{std::random_device{}()}); //3 random ints
    
    
    //std::rotate
    std::vector<int> rot{1,4,6,32,-1,3,7};
    std::rotate(rot.begin(), rot.begin()+2, rot.end()); //6,32,-1,3,7,1,4 -> pop from begin, push at the end
    std::rotate(rot.begin(), rot.begin()+2, rot.end()-1);//skip last element
    
    
    //std::shuffle
    
    // 1. Obtain a non-deterministic seed from the OS/hardware
    std::random_device rd;
    // 2. Seed the Mersenne Twister PRNG engine with rd()
    std::mt19937 gen(rd());
    std::vector<int> shuf{1, 2, 3, 4, 5, 6, 8};
    std::shuffle(shuf.begin(), shuf.end(), gen);
    
    
    //std::unique
    std::vector<int> un{1, 2, 3, ,3,4, 5, 6, 11, 21, 123, 4, 5, 6, 8};
    auto last = std::unique(un.begin(), un.end());
    std::erase(last, un.end());
    
    
    //std::transform
    std::vector<int> ou;
    std::transform(un.begin(), un.end(), std::back_inserter(ou), [](int x){ return x * x;} );
    
    
    //std::partition, std::is_partitioned
    std::vector<int> vv{1,3,5,7};
    std::vector<int> vb{1,7,4,3}; //false
    auto predicate = [](int i){return i<4;};
    
    //use this to check before applying partition
    auto vv_test = std::is_partitioned(vv.begin(), vv.end(), predicate); //true
    auto vb_test = std::is_partitioned(vv.begin(), vv.end(), predicate); //false
    
    //swapping elements to satisfy the condition
    auto it6 = std::partition(vb.begin(), vb.end(), predicate);
    
    
    //std::partition_point partition_copy
    std::vector<int> vn{1,7,4,3}; //false
    //return the first point that does not satisfy the condition
    auto point = std::partition_point(vn.begin(), vn.end(), predicate);
    std::vector<int> left;
    std::vector<int> right;
    std::partition_copy(vn.begin(), vn.end(), left, right, predicate);
    
    
    //std::sort - sorts a range into ascending order; stable_sort -sorts a range of elements while preserbing order between equal elements
    std::vector<int> c{1,2,7,4,2,-2,5};
    std::sort(c.begin(), c.end(), std::greater<int>());
    //stable_sort to be used with unorder_maps etc
    
    
    //std::is_sorted, is_sorted_until
    static_assert(std::is_sorted(c.begin(), c.end(), "is sorted!");
    auto it9 = std::is_sorted_until(c.begin(), c.end());
    
    
    //nth_element - partially sorts the given range making sure that it is partitioned by the given element (pivoting around nth element
    //and partial_sort()(median filter use case)
    std::vector<int> nth{1,2,7,145,765,1,455,4,2,-2,5};
    auto med = nth.begin() + nth.size() / 2;
    std::nth_element(nth.begin(), med, nth.end());
    
    std::vector<int> scores{1, 2, 7, 145, 765, 1, 455, 4, 2, -2, 5};
    // We only care about the top 3 highest scores.
    // std::greater<int>() sorts from largest to smallest.
    auto top3_end = scores.begin() + 3;
    std::partial_sort(scores.begin(), top3_end, scores.end(), std::greater<int>());

    std::cout << "Top 3 scores: ";
    for (auto it = scores.begin(); it != top3_end; ++it) {
        std::cout << *it << " ";
    }
    //765 455 145
    
    
    //std::inplace_merge, std::merge
    


                  
                  

                  
                  
    
    
    return 0;
}

