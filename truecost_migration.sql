-- Эти изменения также выполняются автоматически при открытии FinanceRepository.
ALTER TABLE operations ADD COLUMN purchase_reason TEXT NOT NULL DEFAULT 'Не указана';
ALTER TABLE operations ADD COLUMN is_necessary INTEGER NOT NULL DEFAULT 1 CHECK(is_necessary IN (0, 1));

CREATE TABLE IF NOT EXISTS truecost_settings (
    id INTEGER PRIMARY KEY CHECK(id = 1),
    monthly_income INTEGER NOT NULL CHECK(typeof(monthly_income) = 'integer' AND monthly_income > 0),
    monthly_work_hours INTEGER NOT NULL CHECK(typeof(monthly_work_hours) = 'integer' AND monthly_work_hours > 0),
    updated_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP
);
