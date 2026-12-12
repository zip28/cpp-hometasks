// Here is my project
// The logs and debugging are made by deepseek
// the rest is my handmade humanslop

#include <algorithm>
#include <cmath>
#include <cstring>
#include <iostream>
#include <memory>
#include <random>
#include <string>
#include <vector>

using namespace std;

//=================================
// Randoms

static thread_local std::mt19937 engine;
int randomBetween(int lo, int hi) {
  std::uniform_int_distribution<int> d(lo, hi);
  return d(engine);
}
double randomUniform() {
  return std::uniform_real_distribution<double>(0.0, 1.0)(engine);
}
bool randomChance(double p) { return randomUniform() < p; }

static int g_logSampleCount = 10;
static int g_loggedThisStep = 0;
static bool g_logEnabled = true;

static int g_nextAgentId = 0;

//==================================

struct Config {
  int numTrees = 5000;
  int steps = 300;
  double mutationRate = 0.01;
  int initialPop = -1;
  int groupLimit = 1000;

  double payoffBothCoop = 1.5;
  double payoffDefectVsCoop = 2.0;
  double payoffCoopVsDefect = 0;
  double payoffBothDefect = 0.9;
  double payoffAlone = 2.0;

  int cleverSimPop = 1000;
  int cleverSimTrees = 1000;
  int cleverSimMoves = 100;
  int logSampleCount = 10;

  double altruistFraction = 0.5;

  bool countOnlyChosen = true;
  bool useCleverAgents = true;

  double experienceSumThershold = 10.0;
  double experinceSumDevisor = 2.0;

  unsigned long seed = 0;
};

//================================

enum class Strategy { Altruistic, Selfish };

struct Payoffs {
  double bothCoop, defectVsCoop, coopVsDefect, bothDefect, alone;
};

struct SimContext {
  Payoffs payoffs;
  int cleverSimPop;
  int cleverSimTrees;
  int cleverSimMoves;
  bool countOnlyChosen = true;
  double expSumThreshold = 1000.0;
  double expSumDivisor = 2.0;
};

static const char *strategyName(Strategy s) {
  return s == Strategy::Altruistic ? "ALT" : "SELF";
}

class Agent {
public:
  explicit Agent(bool chosen = false) : isChosenOne(chosen) {}
  virtual ~Agent() = default;
  virtual bool collaboratesWith(const Agent &other) const = 0;
  virtual std::unique_ptr<Agent> reproduce(const SimContext &ctx) const = 0;
  virtual Strategy getStrategy() const = 0;
  bool isChosenOne;
  virtual void beginTurn() {}
  virtual void onOtherCooperated(bool cooperated) {}
  virtual bool IsChosenOne() const { return isChosenOne; }
};

class SimpleAgent : public Agent {
public:
  Strategy strategy;
  bool collaboratesWith(const Agent &other) const override {
    (void)other;
    return strategy == Strategy::Altruistic;
  }
  SimpleAgent(Strategy strat, bool chosen) : Agent(chosen), strategy(strat) {}
  void beginTurn() override {}
  void onOtherCooperated(bool /*cooperated*/) override {}
  Strategy getStrategy() const override { return strategy; }
  std::unique_ptr<Agent> reproduce(const SimContext &c) const override {
    (void)c;
    return std::make_unique<SimpleAgent>(strategy, isChosenOne);
  }
};

class Simulation;

class CleverAgent : public Agent {
public:
  int id_;
  double good_experience;
  double bad_experience;
  Strategy currentStrategy;
  SimContext ctx;

  CleverAgent(const SimContext &c, double good, double bad)
      : id_(g_nextAgentId++), good_experience(good), bad_experience(bad),
        currentStrategy(Strategy::Altruistic), ctx(c) {}

  bool collaboratesWith(const Agent &other) const override {
    (void)other;
    return currentStrategy == Strategy::Altruistic;
  }
  Strategy getStrategy() const override { return currentStrategy; }
  std::unique_ptr<Agent> reproduce(const SimContext &c) const override {
    return std::make_unique<CleverAgent>(c, good_experience, bad_experience);
  }
  void onOtherCooperated(bool cooperated) override {
    if (cooperated)
      good_experience += 1.0;
    else
      bad_experience += 1.0;
    if (ctx.expSumDivisor > 1.0 &&
        good_experience + bad_experience > ctx.expSumThreshold) {
      good_experience /= ctx.expSumDivisor;
      bad_experience /= ctx.expSumDivisor;
    }
  }

  double altruistFraction() const {
    double total = good_experience + bad_experience;
    if (total <= 0.0)
      return 0.5;
    return good_experience / total;
  }

private:
  void ChooseStrategy();
  void beginTurn() override { ChooseStrategy(); }
};

class Simulation {
public:
  SimContext _ctx;

  static double payoffFromFlags(bool selfCoop, bool otherCoop,
                                const Payoffs &p) {
    if (selfCoop && otherCoop)
      return p.bothCoop;
    if (selfCoop && !otherCoop)
      return p.coopVsDefect;
    if (!selfCoop && otherCoop)
      return p.defectVsCoop;
    return p.bothDefect;
  }

  Config cfg_;
  SimContext ctx_;
  Payoffs payoffs_;
  vector<unique_ptr<Agent>> agents_;
  size_t carryingCap_ = 0;
  int initialPop_ = 0;
  int lastTreesUsed_ = 0;
  int lastTurnActors_ = 0;
  int lastTurnChoseAlt_ = 0;
  int lastTurnChoseSelf_ = 0;
  int lastTurnPaired_ = 0;
  long long lastTurnContributions_ = 0;

  bool verbose_ = true;
  int currentStep_ = 0;

  void InitPopulation() {
    carryingCap_ = (size_t)cfg_.numTrees * 2;
    initialPop_ = cfg_.initialPop;
    if (initialPop_ < 0)
      initialPop_ = (int)carryingCap_;
    if (initialPop_ > (int)carryingCap_)
      initialPop_ = (int)carryingCap_;

    agents_.clear();
    agents_.reserve(initialPop_);

    if (cfg_.useCleverAgents) {
      for (int i = 0; i < initialPop_; ++i)
        agents_.push_back(std::make_unique<CleverAgent>(ctx_, 0.0, 0.0));
    } else {
      for (int i = 0; i < initialPop_; ++i) {
        Strategy s = randomChance(cfg_.altruistFraction) ? Strategy::Altruistic
                                                         : Strategy::Selfish;
        agents_.push_back(std::make_unique<SimpleAgent>(s, false));
      }
    }
  }

  Simulation(Config &cfg, bool reseed = true, bool verbose = true)
      : cfg_(cfg), verbose_(verbose) {
    payoffs_.bothCoop = cfg.payoffBothCoop;
    payoffs_.defectVsCoop = cfg.payoffDefectVsCoop;
    payoffs_.coopVsDefect = cfg.payoffCoopVsDefect;
    payoffs_.bothDefect = cfg.payoffBothDefect;
    payoffs_.alone = cfg.payoffAlone;

    ctx_.payoffs = payoffs_;
    ctx_.cleverSimPop = cfg.cleverSimPop;
    ctx_.cleverSimTrees = cfg.cleverSimTrees;
    ctx_.cleverSimMoves = cfg.cleverSimMoves;
    ctx_.countOnlyChosen = cfg.countOnlyChosen;
    ctx_.expSumThreshold = cfg.experienceSumThershold;
    ctx_.expSumDivisor = cfg.experinceSumDevisor;

    if (reseed) {
      if (cfg.seed != 0)
        engine.seed((uint32_t)cfg.seed);
      else
        engine.seed(std::random_device{}());
    }

    InitPopulation();
  }

  void resolveTree(Agent *a, Agent *b, vector<unique_ptr<Agent>> &nextGen) {
    bool aCoop = b ? a->collaboratesWith(*b) : false;
    bool bCoop = b ? b->collaboratesWith(*a) : false;

    if (aCoop)
      ++lastTurnContributions_;
    if (bCoop)
      ++lastTurnContributions_;

    double ra = b ? payoffFromFlags(aCoop, bCoop, payoffs_) : payoffs_.alone;
    double rb = b ? payoffFromFlags(bCoop, aCoop, payoffs_) : 0.0;

    if (b) {
      a->onOtherCooperated(bCoop);
      b->onOtherCooperated(aCoop);
    }

    auto breed = [&](Agent *parent, double r) {
      int whole = (int)std::floor(r);
      int extras = randomChance(r - whole) ? 1 : 0;
      for (int k = 0; k < whole + extras; ++k)
        nextGen.push_back(parent->reproduce(ctx_));
    };
    breed(a, ra);
    if (b)
      breed(b, rb);
  }

  void DoStep() {
    if (verbose_ && g_logEnabled)
      g_loggedThisStep = 0;

    lastTurnActors_ = (int)agents_.size();
    lastTurnChoseAlt_ = 0;
    lastTurnChoseSelf_ = 0;
    lastTurnContributions_ = 0;

    for (auto &ag : agents_) {
      ag->beginTurn();
      if (ag->getStrategy() == Strategy::Altruistic)
        ++lastTurnChoseAlt_;
      else
        ++lastTurnChoseSelf_;
    }

    std::shuffle(agents_.begin(), agents_.end(), engine);

    vector<unique_ptr<Agent>> nextGen;
    nextGen.reserve(agents_.size() * 4);

    size_t idx = 0;
    int treesUsed = 0;
    for (int t = 0; t < cfg_.numTrees && idx < agents_.size(); ++t) {
      Agent *a = agents_[idx++].get();
      Agent *b = (idx < agents_.size()) ? agents_[idx++].get() : nullptr;
      ++treesUsed;
      resolveTree(a, b, nextGen);
    }

    lastTreesUsed_ = treesUsed;
    agents_.swap(nextGen);

    if (g_logEnabled && verbose_) {
      int survAlt = 0, survSelf = 0;
      double sumGood = 0.0, sumBad = 0.0;
      int nClever = 0;
      for (auto &ag : agents_) {
        if (ag->getStrategy() == Strategy::Altruistic)
          ++survAlt;
        else
          ++survSelf;
        if (auto *ca = dynamic_cast<CleverAgent *>(ag.get())) {
          sumGood += ca->good_experience;
          sumBad += ca->bad_experience;
          ++nClever;
        }
      }
      cout << "[step " << currentStep_ << "] "
           << "pop_in=" << lastTurnActors_ << " pop_out=" << agents_.size()
           << " trees=" << lastTreesUsed_
           << " | chose: alt=" << lastTurnChoseAlt_
           << " self=" << lastTurnChoseSelf_
           << " contrib=" << lastTurnContributions_
           << " | survive: alt=" << survAlt << " self=" << survSelf;
      if (nClever > 0)
        cout << " | avg_exp good=" << (sumGood / nClever)
             << " bad=" << (sumBad / nClever);
      cout << "\n";
    }
  }

  void AddAgent(std::unique_ptr<Agent> agent) {
    agents_.push_back(std::move(agent));
  }

  size_t run() {
    int moves = cfg_.steps;
    if (moves < 0)
      moves = 0;

    for (int step = 0; step < moves && !agents_.empty(); ++step) {
      currentStep_ = step;
      DoStep();
    }

    if (g_logEnabled && verbose_) {
      int alt = 0, self = 0;
      double sumGood = 0.0, sumBad = 0.0;
      int nClever = 0;
      for (auto &ag : agents_) {
        if (ag->getStrategy() == Strategy::Altruistic)
          ++alt;
        else
          ++self;
        if (auto *ca = dynamic_cast<CleverAgent *>(ag.get())) {
          sumGood += ca->good_experience;
          sumBad += ca->bad_experience;
          ++nClever;
        }
      }
      cout << "\n=== SIMULATION COMPLETE ===\n"
           << "steps_run=" << currentStep_ + 1
           << "  final_pop=" << agents_.size() << "  alt=" << alt
           << "  self=" << self;
      if (nClever > 0)
        cout << "  avg_exp good=" << (sumGood / nClever)
             << " bad=" << (sumBad / nClever);
      cout << "\n";
    }

    if (!cfg_.countOnlyChosen)
      return agents_.size();
    else {
      int cnt = 0;
      for (size_t i = 0; i < agents_.size(); ++i)
        if (agents_[i]->IsChosenOne())
          ++cnt;
      return (size_t)cnt;
    }
  }

  const vector<unique_ptr<Agent>> &agents() const { return agents_; }
};

void CleverAgent::ChooseStrategy() {
  Config ImaginationConfig;
  ImaginationConfig.useCleverAgents = false;
  ImaginationConfig.initialPop = ctx.cleverSimPop;
  ImaginationConfig.numTrees = ctx.cleverSimTrees;
  ImaginationConfig.steps = ctx.cleverSimMoves;
  ImaginationConfig.altruistFraction = altruistFraction();

  ImaginationConfig.payoffBothCoop = ctx.payoffs.bothCoop;
  ImaginationConfig.payoffDefectVsCoop = ctx.payoffs.defectVsCoop;
  ImaginationConfig.payoffCoopVsDefect = ctx.payoffs.coopVsDefect;
  ImaginationConfig.payoffBothDefect = ctx.payoffs.bothDefect;
  ImaginationConfig.payoffAlone = ctx.payoffs.alone;

  Simulation sim1(ImaginationConfig, false, false);
  Simulation sim2(ImaginationConfig, false, false);
  SimpleAgent agent1(Strategy::Altruistic, true);
  SimpleAgent agent2(Strategy::Selfish, true);

  sim1.AddAgent(make_unique<SimpleAgent>(agent1));
  sim2.AddAgent(make_unique<SimpleAgent>(agent2));

  size_t num1 = sim1.run();
  size_t num2 = sim2.run();

  if (num1 == num2)
    currentStrategy =
        randomChance(0.5) ? Strategy::Altruistic : Strategy::Selfish;
  else
    currentStrategy = num1 > num2 ? Strategy::Altruistic : Strategy::Selfish;

  if (g_logEnabled && g_loggedThisStep < g_logSampleCount) {
    ++g_loggedThisStep;
    cout << "    decide id=" << id_ << " good=" << good_experience
         << " bad=" << bad_experience << " frac=" << altruistFraction()
         << " sim:alt=" << num1 << " self=" << num2 << " -> "
         << strategyName(currentStrategy) << "\n";
  }
}

int main(int argc, char **argv) {
  (void)argc;
  (void)argv;
  Config cfg;

  Simulation sim(cfg);
  size_t finalPop = sim.run();

  cout << "Population on final move: " << finalPop << "\n";
  return 0;
}
