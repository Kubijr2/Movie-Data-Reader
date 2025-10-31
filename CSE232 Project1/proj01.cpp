// Cole Kubistek PID:181412466 CSE232 Project1
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

//////////////////////////// Your Code //////////////////////////
#include <cmath>
#include <iomanip>
using std::vector, std::endl;
/////////////////////////////////////////////////////////////////

void load_dictionary(const std::string &filename,
                     std::vector<std::string> &positiveWords,
                     std::vector<std::string> &negativeWords);
void load_dataset(const std::string &filename, std::vector<std::string> &titles,
                  std::vector<int> &years, std::vector<double> &ratings,
                  std::vector<std::string> &reviews);

//////////////////////////// Your Code //////////////////////////
// Data count function
int data_count(const vector<std::string>amounts);

// Means function
double mean(const vector<double>means);

// Standard deviation function
double standard_deviation(const vector<double>sds);

// Minimum rating function
double min_rating(const vector<double>ratings);

// Maximum rating function
double max_rating(const vector<double>ratings);

// Sentiment Analysis Function
int sentiment_analysis(const std::string &reviews, const vector<std::string> &positiveWords, const vector<std::string> &negativeWords);

// Overall Best Function
std::string overall_best(const vector<std::string> titles1, const vector<std::string> titles2, const vector<double> ratings1, const vector<double> ratings2);

// Overall Worst Function
std::string overall_worst(const vector<std::string> titles1, const vector<std::string> titles2, const vector<double> ratings1, const vector<double> ratings2);
/////////////////////////////////////////////////////////////////

// The main function
int main() {
  // File paths
  const std::string dataset1_path{"set1.csv"};
  const std::string dataset2_path{"set2.csv"};
  const std::string dictionary_path{"dictionary.txt"};

  // Load the word dictionary
  std::vector<std::string> positiveWords, negativeWords;
  load_dictionary(dictionary_path, positiveWords, negativeWords);

  // Load the datasets
  std::vector<std::string> titles1, titles2;
  std::vector<int> years1, years2;
  std::vector<double> ratings1, ratings2;
  std::vector<std::string> reviews1, reviews2;

  load_dataset(dataset1_path, titles1, years1, ratings1, reviews1);
  load_dataset(dataset2_path, titles2, years2, ratings2, reviews2);

  //////////////////////////// Your Code //////////////////////////
  // Handle edge case of empty or non-existent data set
  if(titles1.empty() || titles2.empty())
  {
    std::cout << "One or both of the datasets could not be loaded! Please rerun with proper datasets." << endl;
    return 1;
  }

  // Handle edge case of empty dictionary file
  if(positiveWords.empty() || negativeWords.empty())
  {
    std::cout << "Dictionary file is incomplete. Please rerun with a fixed dictionary file of positive and negative words." << endl;
    return 1;
  }

  // Declare needed variables
  int amount1{data_count(titles1)}, amount2{data_count(titles2)};
  double mean1{mean(ratings1)}, mean2{mean(ratings2)};
  double standev1{standard_deviation(ratings1)}, standev2{standard_deviation(ratings2)};
  double min1{min_rating(ratings1)}, min2{min_rating(ratings2)};
  double max1{max_rating(ratings1)}, max2{max_rating(ratings2)};
  int positives1{0}, negatives1{0}, inconclusives1{0};
  int positives2{0}, negatives2{0}, inconclusives2{0};

  // Determine amounts of positive and negative reviews
  for (std::string review : reviews1)
  {
    int result = sentiment_analysis(review, positiveWords, negativeWords);
    if(result == 1)
      positives1++;
    else if(result == -1)
      negatives1++;
    else
      inconclusives1++;
  }
  for (std::string review : reviews2)
  {
    int result = sentiment_analysis(review, positiveWords, negativeWords);
    if(result == 1)
      positives2++;
    else if(result == -1)
      negatives2++;
    else
      inconclusives2++;
  }

  std::cout << "\t\tSet 1\tSet 2" << endl;
  std::cout << "------------------------------------------------" << endl;
  std::cout << "Count:\t\t" << amount1 << "\t" << amount2 << endl;
  std::cout << "Mean:\t\t" << mean1 << "\t" << mean2 << endl;
  std::cout << "STDV:\t\t" << standev1 << "\t" << standev2 << endl;
  std::cout << "Min:\t\t" << min1 << "\t" << min2 << endl;
  std::cout << "Max:\t\t" << max1 << "\t" << max2 << endl;
  std::cout << "Pos:\t\t" << positives1 << "\t" << positives2 << endl;
  std::cout << "Neg:\t\t" << negatives1 << "\t" << negatives2 << endl;
  std::cout << "Inc:\t\t" << inconclusives1 << "\t" << inconclusives2 << endl;
  std::cout << "Overall Best Title: " << overall_best(titles1, titles2, ratings1, ratings2) << endl;
  std::cout << "Overall Worst Title: " << overall_worst(titles1, titles2, ratings1, ratings2) << endl;
  /////////////////////////////////////////////////////////////////

  return 0;
}

// Loads the dictionary.txt file into two vectors of positiveWords and
// negativeWords
void load_dictionary(const std::string &filename,
                     std::vector<std::string> &positiveWords,
                     std::vector<std::string> &negativeWords) {
  std::ifstream file(filename);
  if (!file.is_open()) {
    std::cerr << "Error opening dictionary file." << std::endl;
    return;
  }
  std::string line;
  std::getline(file, line);
  const char delimiter{','};
  std::string token;
  std::stringstream posStream(line);
  while (std::getline(posStream, token, delimiter)) {
    positiveWords.push_back(token);
  }
  std::getline(file, line);
  std::stringstream negStream(line);
  while (std::getline(negStream, token, delimiter)) {
    negativeWords.push_back(token);
  }
}

// Loads the dataset into tokens representing each column
void load_dataset(const std::string &filename, std::vector<std::string> &titles,
                  std::vector<int> &years, std::vector<double> &ratings,
                  std::vector<std::string> &reviews) {
  std::ifstream file(filename);
  if (!file.is_open()) {
    std::cerr << "Error opening dataset file: " << filename << std::endl;
    return;
  }
  std::string line, title, review;
  int year;
  double rating;
  std::string temp;  // Skip the first line of the datasets (headers)
  getline(file, line);
  while (getline(file, line)) {
    std::stringstream ss(line);

    getline(ss, title, ',');
    getline(ss, temp, ',');
    year = std::stoi(temp);
    getline(ss, temp, ',');
    rating = std::stod(temp);
    getline(ss, review);
    titles.push_back(title);
    years.push_back(year);
    ratings.push_back(rating);
    reviews.push_back(review);
  }
  file.close();
}

//////////////////////////// Your Code //////////////////////////
// Data count function
int data_count(const vector<std::string>amounts)
{
  // Return the data count of the data set
  return static_cast<int>(amounts.size());
}

// Means function
double mean(const vector<double>means)
{
  // Calculate mean of data set
  std::cout << std::fixed << std::setprecision(2);

  double main_mean{0.0};
  double count{0.0};
  for (double mean : means)
  {
    main_mean += mean;
    ++count;
  }
  main_mean/=count;
  // Return the mean of the data set
  return main_mean;
}

// Standard deviation function
double standard_deviation(const vector<double>sds)
{
  std::cout << std::fixed << std::setprecision(2);

  // Calculate means needed for standard deviation calculation
  double sd1{0.0};
  double main_mean{0.0};
  double count{0.0};
  for (double mean : sds)
  {
    main_mean += mean;
    ++count;
  }
  main_mean/=count;
  
  // Calculate standard deviation for data set
  for (double sd : sds)
  {
    sd1 += std::pow(sd - main_mean, 2);
  }
  sd1/=count;
  sd1 = std::sqrt(sd1);
  // Return the standard deviation of the data set
  return sd1;
}

// Minimum rating function
double min_rating(const vector<double>ratings)
{
  std::cout << std::fixed << std::setprecision(2);

  // Find the min in data set
  double minr{ratings.at(0)};
  for(double rating : ratings)
  {
    if(rating <= minr)
      minr = rating;
  }
  // Return the min number in the data set
  return minr;
}

// Maximum rating function
// Minimum rating function
double max_rating(const vector<double>ratings)
{
  std::cout << std::fixed << std::setprecision(2);

  // Find the max in data set
  double maxr{ratings.at(0)};
  for(double rating : ratings)
  {
    if(rating >= maxr)
      maxr = rating;
  }
  // Return the max value in the data set
  return maxr;
}

// Sentiment Analysis Function
int sentiment_analysis(const std::string &review, const vector<std::string> &positiveWords, const vector<std::string> &negativeWords)
{
  std::string word;
  int positive{0};
  int negative{0};
  std::istringstream stream(review);

  while(stream >> word)
  {
    // Convert review to lowercase
    for (char &c : word)
    {
      c = std::tolower(c);
    }

    std::string fixedWord = "";
    for(int i = 0; i < static_cast<int>(word.size()); ++i)
    {
      char c = word[i];
      
      // If the character is in the alphabet, add to the current word
      if(std::isalpha(c))
      {
        fixedWord += c;
      }
    }

    // Check if the word is positive
    for (int j = 0; j < static_cast<int>(positiveWords.size()); ++j)
    {
      if(fixedWord == positiveWords[j])
      {
        positive++;
        break;
      }
    }

    // Check if the word is negative
    for (int j = 0; j < static_cast<int>(negativeWords.size()); ++j)
    {
      if(fixedWord == negativeWords[j])
      {
        negative++;
        break;
      }
    }
  }
  
  // Determine if review is overall positive or negative
  if(positive > negative)
    return 1;
  else if(negative > positive)
    return -1;
  else
    return 0;
}

// Overall Best Function
std::string overall_best(const vector<std::string> titles1, const vector<std::string> titles2, const vector<double> ratings1, const vector<double> ratings2)
{
  double bestRating{0.0};
  std::string bestTitle;
  int index1{0}, index2{0};

  // Loop through the first data set
  for(double rating : ratings1)
  {
    if(rating > bestRating)
    {
      bestRating = rating;
      bestTitle = titles1[index1];
    }
    else if(rating == bestRating)
      bestTitle += " & " + titles1[index1];
    index1++;
  }
  
  // Loop through the second data set
  for(double rating : ratings2)
  {
    if(rating > bestRating)
    {
      bestRating = rating;
      bestTitle = titles2[index2];
    }
    else if(rating == bestRating)
      bestTitle += " & " + titles2[index2];
    index2++;
  }

  // Return the title of the overall best rated movie
  return bestTitle;
}

// Overall Worst Function
std::string overall_worst(const vector<std::string> titles1, const vector<std::string> titles2, const vector<double> ratings1, const vector<double> ratings2)
{
  double worstRating{10.0};
  std::string worstTitle;
  int index1{0}, index2{0};

  // Loop through the first data set
  for(double rating : ratings1)
  {
    if(rating < worstRating)
    {
      worstRating = rating;
      worstTitle = titles1[index1];
    }
    else if(rating == worstRating)
      worstTitle += " & " + titles1[index1];
    index1++;
  }
  
  // Loop through the second data set
  for(double rating : ratings2)
  {
    if(rating < worstRating)
    {
      worstRating = rating;
      worstTitle = titles2[index2];
    }
    else if(rating == worstRating)
      worstTitle += " & " + titles2[index2];
    index2++;
  }

  // Return the title of the overall best rated movie
  return worstTitle;
}
/////////////////////////////////////////////////////////////////