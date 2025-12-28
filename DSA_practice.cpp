#include <iostream>
#include <unordered_map>
#include <vector>

int main()
{
    std::vector<int> nums = {1, 2, 2, 3, 4, 5};
    std::unordered_map<int, int> s;

    int target = 4;
    int count = 0;
    for (int i = 0; i < nums.size(); i++)
    {
        int need = target - nums[i];
        if (s.find(need) != s.end())
        {
            count += s[need];
        }
        s[nums[i]]++;
    }

    std::cout << count;
}