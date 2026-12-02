#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdlib>
#include <utility>

using namespace std;

enum Cat
{
  satisfied,
  unsatisfied,
  normal,
  completed
};

class Formula
{
public:
  int num_vars;
  vector<int> literals;
  vector<int> literal_frequency;
  vector<int> literal_polarity;
  vector<vector<int>> clauses;

  Formula() { num_vars = 0; }  

  void recalculate_stats()
  {
    literal_frequency.assign(num_vars, 0);
    literal_polarity.assign(num_vars, 0);
    literals.assign(num_vars, -1);

    for (int i = 0; i < clauses.size(); i++)
    {
      for (int j = 0; j < clauses[i].size(); j++)
      {
        int lit = clauses[i][j];
        int var = lit / 2;

        literal_frequency[var]++;

        if (lit % 2 == 0)
        {
          literal_polarity[var]++;
        }
        else
        {
          literal_polarity[var]--;
        }
      }
    }
  }
};

void erro(const string &msg){
  cout << "Erro: " << msg << endl;
  exit(1);
}

Formula readCNF(string filename)
{
  ifstream file(filename);
  if (!file.is_open())
  {
    erro("não foi possível abrir o arquivo");
  }

  Formula formula;
  char c;
  string s;
  int clause_count = -1;
  bool header_found = false;

  while (file >> c)
  {
    if (c == 'c')
    {
      getline(file, s);
    }
    else if (c == 'p')
    {
      file >> s;
      if(s!= "cnf"){
        erro("cabeçalho invalido");
      }
      if(!(file >> formula.num_vars>>clause_count)){
        erro("cabeçalho invalido");
      }
      header_found = true;
      break;
    }
  }

  if(!header_found){
    erro("cabeçalho invalido");
  }
  if(formula.num_vars <=0){
    erro("o numero de variaveis deve ser maior que 0");
  }
  if(clause_count<=0){
    erro("o numero de clausulas deve ser maior que 0");
  }

  formula.clauses.resize(clause_count);
  vector<bool> usada(formula.num_vars, false);
  int vars_distintas=0;

  for (int i = 0; i < clause_count; i++)
  {
    int literal;
    bool terminou=false;
    while (file >> literal)
    {
      if (literal == 0)
      {
        terminou=true;
        break;
      }
      int var = abs(literal);
      if(var>formula.num_vars){
        erro("numero de variaveis diferente do declarado");
      }
      if(!usada[var-1]){
        usada[var-1]=true;
        vars_distintas++;
      }

      if(literal>0){
        formula.clauses[i].push_back(2*(var-1));
      }else{
        formula.clauses[i].push_back(2*(var-1)+1);
      }
    }

    if(!terminou){
      erro("numero de clausulas diferente do declarado");
    }
  }
    int extra;
    if(file>>extra){
      erro("numero de clausulas diferente do declarado");
    }

    if(vars_distintas != formula.num_vars){
      erro("numero de variaveis diferente do declarado");
    }

  file.close();
  formula.recalculate_stats();
  return formula;
}

class SATSolverDPLL
{
private:
  int unit_propagate(Formula &f);
  int DPLL(Formula f);
  int apply_transform(Formula &f, int literal_to_apply);

public:
  bool is_sat(Formula &f);
};

int SATSolverDPLL::unit_propagate(Formula &f)
{
  bool unit_clause_found;
  if (f.clauses.size() == 0)
  {
    return Cat::satisfied;
  }

  do
  {
    unit_clause_found = false;
    for (int i = 0; i < f.clauses.size(); i++)
    {
      if (f.clauses[i].size() == 1)
      {
        unit_clause_found = true;
        int lit = f.clauses[i][0];
        f.literals[lit / 2] = lit % 2;
        f.literal_frequency[lit / 2] = -1;

        int result = apply_transform(f, lit / 2);
        if (result == Cat::satisfied || result == Cat::unsatisfied)
        {
          return result;
        }
        break;
      }
      else if (f.clauses[i].size() == 0)
      {
        return Cat::unsatisfied;
      }
    }
  } while (unit_clause_found);

  return Cat::normal;
}

int SATSolverDPLL::apply_transform(Formula &f, int literal_to_apply)
{
  int value_to_apply = f.literals[literal_to_apply];

  for (int i = 0; i < f.clauses.size(); i++)
  {
    for (int j = 0; j < f.clauses[i].size(); j++)
    {
      if ((2 * literal_to_apply + value_to_apply) == f.clauses[i][j])
      {
        f.clauses.erase(f.clauses.begin() + i);
        i--;
        if (f.clauses.size() == 0)
        {
          return Cat::satisfied;
        }
        break;
      }
      else if (f.clauses[i][j] / 2 == literal_to_apply)
      {
        f.clauses[i].erase(f.clauses[i].begin() + j);
        j--;
        if (f.clauses[i].size() == 0)
        {
          return Cat::unsatisfied;
        }
        break;
      }
    }
  }
  return Cat::normal;
}

int SATSolverDPLL::DPLL(Formula f)
{
  int result = unit_propagate(f);
  if (result == Cat::satisfied)
    return Cat::satisfied;
  if (result == Cat::unsatisfied)
    return Cat::unsatisfied;

  int max_freq = -1;
  int variavel_escolhida = 0;

  for (int k = 0; k < f.literal_frequency.size(); k++)
  {
    if (f.literal_frequency[k] > max_freq)
    {
      max_freq = f.literal_frequency[k];
      variavel_escolhida = k;
    }
  }

  for (int j = 0; j < 2; j++)
  {
    Formula new_f;
    if (j == 0)
      new_f = f;         
    else
      new_f = std::move(f);   

    if (new_f.literal_polarity[variavel_escolhida] > 0)
    {
      new_f.literals[variavel_escolhida] = j;
    }
    else
    {
      new_f.literals[variavel_escolhida] = (j + 1) % 2;
    }

    new_f.literal_frequency[variavel_escolhida] = -1;

    int transform_result = apply_transform(new_f, variavel_escolhida);

    if (transform_result == Cat::satisfied)
      return Cat::satisfied;
    if (transform_result == Cat::unsatisfied)
      continue;

    if (DPLL(std::move(new_f)) == Cat::satisfied)
      return Cat::satisfied;
  }

  return Cat::unsatisfied;
}

bool SATSolverDPLL::is_sat(Formula &f)
{
  return DPLL(std::move(f)) == Cat::satisfied;
}

bool check_difference(const Formula &F_base, const vector<int> &C_alvo, SATSolverDPLL &solver)
{
  Formula f = F_base;

  for (int i = 0; i < C_alvo.size(); i++)
  {
    int lit = C_alvo[i];
    int negated_lit;

    if (lit % 2 == 0)
    {
      negated_lit = lit + 1;
    }
    else
    {
      negated_lit = lit - 1;
    }

    f.clauses.push_back({negated_lit});
  }

  f.recalculate_stats();
  return solver.is_sat(f);
}

bool check_equivalence(const Formula &f1, const Formula &f2, SATSolverDPLL &solver)
{

  bool found = false;

  int n2 = f2.clauses.size();
  
  #pragma omp parallel for schedule(dynamic)
  // Testa F1 contra F2
  for (int i = 0; i < n2; i++)
  {
    bool ja_achou;
    #pragma omp atomic read
    ja_achou = found;
    if (ja_achou) continue;

    if (check_difference(f1, f2.clauses[i], solver))
    {
      #pragma omp atomic write
      found = true;
    }
  }
  if (found) return false;

  int n1 = f1.clauses.size();
  #pragma omp parallel for schedule(dynamic)
  // Testa F2 contra F1
  for (int i = 0; i < n1; i++)
  {
    bool ja_achou;
    #pragma omp atomic read
    ja_achou = found;
    if (ja_achou) continue;

    if (check_difference(f2, f1.clauses[i], solver))
    {
      #pragma omp atomic write
      found = true;
    }
  }

  return !found;
}

int main(int argc, char *argv[])
{
  if(argc!=3){
    cout<<"Uso: "<<argv[0]<<"<arquivo1.cnf> <arquivo2.cnf>" << endl;
    return 1;
  }
  vector<string> argumentos;
  for (int i = 0; i < argc; i++)
  {
    argumentos.push_back(argv[i]);
  }

  string file1 = argumentos[1];
  string file2 = argumentos[2];

  Formula f1 = readCNF(file1);
  Formula f2 = readCNF(file2);

  int max_vars = max(f1.num_vars, f2.num_vars);
  f1.num_vars = max_vars;
  f2.num_vars = max_vars;

  SATSolverDPLL solver;

  if (check_equivalence(f1, f2, solver) == true)
  {
    cout << "Iguais (Equivalentes)" << endl;
  }
  else
  {
    cout << "Diferentes" << endl;
  }

  return 0;
}