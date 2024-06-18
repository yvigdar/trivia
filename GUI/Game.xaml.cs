using System;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Threading;
using GUI.Responses;

namespace GUI
{
    public partial class Game : Window
    {
        private DispatcherTimer timer;
        private int timeRemaining;
        private int maxTime;
        private int questionsRemaining;
        private int correctAnswers;

        public Game(int time1, int questionCount)
        {
            InitializeComponent();
            maxTime = time1;
            questionsRemaining = questionCount - 1;
            correctAnswers = 0;

            UpdateText();

            StartGame();
        }

        private void StartGame()
        {
            // Send a request to get the first question
            MainWindow.sc.SendMessage(16, new { });
            GetQuestionResponse response = MainWindow.sc.ReceiveResponse<GetQuestionResponse>();

            if (response.Status == 1)
            {
                DisplayQuestion(response.Question, response.Answer1, response.Answer2, response.Answer3, response.Answer4);
                StartTimer(maxTime);
            }
            else
            {
                MessageBox.Show("Failed to get the question.", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }

        private void DisplayQuestion(string question, string answer1, string answer2, string answer3, string answer4)
        {
            QuestionTextBlock.Text = question;
            Answer1Button.Content = answer1;
            Answer2Button.Content = answer2;
            Answer3Button.Content = answer3;
            Answer4Button.Content = answer4;
        }

        private void StartTimer(int seconds)
        {
            timeRemaining = seconds;
            TimeRemainingTextBlock.Text = $"Time Remaining: {timeRemaining}";

            timer = new DispatcherTimer();
            timer.Interval = TimeSpan.FromSeconds(1);
            timer.Tick += Timer_Tick;
            timer.Start();
        }

        private void Timer_Tick(object sender, EventArgs e)
        {
            timeRemaining--;
            TimeRemainingTextBlock.Text = $"Time Remaining: {timeRemaining}";

            if (timeRemaining <= 0)
            {
                timer.Stop();
                SubmitAnswer(0);
            }
        }

        private void AnswerButton_Click(object sender, RoutedEventArgs e)
        {
            Button button = (Button)sender;
            int answerId = Convert.ToInt32(button.Tag);
            SubmitAnswer(answerId);
        }

        private void SubmitAnswer(int answerId)
        {
            timer.Stop();

            // Send a request to submit the answer
            MainWindow.sc.SendMessage(15, new { answerId });
            SubmitAnswerResponse response = MainWindow.sc.ReceiveResponse<SubmitAnswerResponse>();
            
            questionsRemaining--;
            if (response.Status == 1)
            {
                correctAnswers++;
            }
            UpdateText();

            if (response.Status == 1 || response.Status == 3)
            {
                GetNextQuestion();
            }
            else if (response.Status == 2)
            {
                EndGame();
            }
            else
            {
                MessageBox.Show("Failed to submit the answer.", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }

        private void GetNextQuestion()
        {
            // Send a request to get the next question
            MainWindow.sc.SendMessage(16, new { });
            GetQuestionResponse response = MainWindow.sc.ReceiveResponse<GetQuestionResponse>();

            if (response.Status == 1)
            {
                DisplayQuestion(response.Question, response.Answer1, response.Answer2, response.Answer3, response.Answer4);
                StartTimer(maxTime);
            }
            else
            {
                MessageBox.Show("Failed to get the next question.", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }

        private void EndGame()
        {
            // Send a request to get the game results
            MainWindow.sc.SendMessage(14, new { });
            GetGameResultsResponse response = MainWindow.sc.ReceiveResponse<GetGameResultsResponse>();

            if (response.Status == 1 || response.Status == 2)
            {
                Results resultsWindow = new Results(response.Status == 2, response);
                Close();
                resultsWindow.ShowDialog();
                resultsWindow.Close();
            }
            else
            {
                MessageBox.Show("Failed to get the game results.", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }

        private void UpdateText()
        {
            RemainingQuestionsTextBlock.Text = $"Remaining Questions: {questionsRemaining}";
            CorrectAnswersTextBlock.Text = $"Correct Answers: {correctAnswers}";
        }
    }
}