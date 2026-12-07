PRAGMA foreign_keys = ON;

CREATE TABLE accounts (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    name TEXT NOT NULL CHECK(length(trim(name)) > 0),
    account_type TEXT NOT NULL CHECK(account_type IN ('regular', 'savings')),
    balance INTEGER NOT NULL DEFAULT 0 CHECK(typeof(balance) = 'integer'),
    low_balance_threshold INTEGER CHECK(low_balance_threshold IS NULL OR (typeof(low_balance_threshold) = 'integer' AND low_balance_threshold >= 0)),
    is_archived INTEGER NOT NULL DEFAULT 0 CHECK(is_archived IN (0, 1)),
    created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP
);

CREATE TABLE categories (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    name TEXT NOT NULL CHECK(length(trim(name)) > 0),
    name_normalized TEXT NOT NULL CHECK(length(trim(name_normalized)) > 0),
    type TEXT NOT NULL CHECK(type IN ('income', 'expense')),
    icon TEXT,
    color TEXT,
    is_default INTEGER NOT NULL DEFAULT 0 CHECK(is_default IN (0, 1)),
    is_archived INTEGER NOT NULL DEFAULT 0 CHECK(is_archived IN (0, 1)),
    created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP,
    UNIQUE(name_normalized, type)
);

CREATE TABLE operation_templates (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    name TEXT NOT NULL CHECK(length(trim(name)) > 0),
    type TEXT NOT NULL CHECK(type IN ('income', 'expense')),
    amount INTEGER NOT NULL CHECK(typeof(amount) = 'integer' AND amount > 0),
    category_id INTEGER NOT NULL,
    account_id INTEGER NOT NULL,
    is_archived INTEGER NOT NULL DEFAULT 0 CHECK(is_archived IN (0, 1)),
    created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP,
    updated_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY(category_id) REFERENCES categories(id) ON DELETE RESTRICT,
    FOREIGN KEY(account_id) REFERENCES accounts(id) ON DELETE RESTRICT
);

CREATE TABLE operations (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    account_id INTEGER NOT NULL,
    category_id INTEGER,
    template_id INTEGER,
    type TEXT NOT NULL CHECK(type IN ('income', 'expense', 'opening_balance')),
    amount INTEGER NOT NULL CHECK(
        typeof(amount) = 'integer'
        AND ((type = 'opening_balance' AND amount <> 0)
             OR (type IN ('income', 'expense') AND amount > 0))
    ),
    description TEXT,
    operation_date TEXT NOT NULL CHECK(operation_date GLOB '[0-9][0-9][0-9][0-9]-[0-9][0-9]-[0-9][0-9]'),
    created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP,
    updated_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY(account_id) REFERENCES accounts(id) ON DELETE RESTRICT,
    FOREIGN KEY(category_id) REFERENCES categories(id) ON DELETE RESTRICT,
    FOREIGN KEY(template_id) REFERENCES operation_templates(id) ON DELETE SET NULL,
    CHECK(
        (type = 'opening_balance' AND category_id IS NULL)
        OR (type IN ('income', 'expense') AND category_id IS NOT NULL)
    )
);

CREATE UNIQUE INDEX idx_one_opening_balance
ON operations(account_id) WHERE type = 'opening_balance';

CREATE TABLE transfers (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    from_account_id INTEGER NOT NULL,
    to_account_id INTEGER NOT NULL,
    amount INTEGER NOT NULL CHECK(typeof(amount) = 'integer' AND amount > 0),
    description TEXT,
    transfer_date TEXT NOT NULL CHECK(transfer_date GLOB '[0-9][0-9][0-9][0-9]-[0-9][0-9]-[0-9][0-9]'),
    created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY(from_account_id) REFERENCES accounts(id) ON DELETE RESTRICT,
    FOREIGN KEY(to_account_id) REFERENCES accounts(id) ON DELETE RESTRICT,
    CHECK(from_account_id <> to_account_id)
);

CREATE TABLE goals (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    name TEXT NOT NULL CHECK(length(trim(name)) > 0),
    target_amount INTEGER NOT NULL CHECK(typeof(target_amount) = 'integer' AND target_amount > 0),
    account_id INTEGER NOT NULL UNIQUE,
    target_date TEXT CHECK(target_date IS NULL OR target_date GLOB '[0-9][0-9][0-9][0-9]-[0-9][0-9]-[0-9][0-9]'),
    status TEXT NOT NULL DEFAULT 'active' CHECK(status IN ('active', 'completed', 'archived')),
    created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP,
    updated_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY(account_id) REFERENCES accounts(id) ON DELETE RESTRICT
);

CREATE TABLE limits (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    category_id INTEGER NOT NULL,
    amount INTEGER NOT NULL CHECK(typeof(amount) = 'integer' AND amount > 0),
    period TEXT NOT NULL CHECK(period IN ('week', 'month', 'year')),
    start_date TEXT NOT NULL CHECK(start_date GLOB '[0-9][0-9][0-9][0-9]-[0-9][0-9]-[0-9][0-9]'),
    carry_over INTEGER NOT NULL DEFAULT 0 CHECK(carry_over IN (0, 1)),
    carry_over_excess INTEGER NOT NULL DEFAULT 0 CHECK(carry_over_excess IN (0, 1)),
    is_active INTEGER NOT NULL DEFAULT 1 CHECK(is_active IN (0, 1)),
    created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY(category_id) REFERENCES categories(id) ON DELETE RESTRICT
);

CREATE UNIQUE INDEX idx_unique_active_limit
ON limits(category_id, period) WHERE is_active = 1;

CREATE TABLE limit_periods (
    id INTEGER PRIMARY KEY,
    limit_id INTEGER NOT NULL,
    period_start TEXT NOT NULL CHECK(period_start GLOB '[0-9][0-9][0-9][0-9]-[0-9][0-9]-[0-9][0-9]'),
    period_end TEXT NOT NULL CHECK(period_end GLOB '[0-9][0-9][0-9][0-9]-[0-9][0-9]-[0-9][0-9]'),
    limit_amount INTEGER NOT NULL CHECK(typeof(limit_amount) = 'integer' AND limit_amount > 0),
    spent_amount INTEGER NOT NULL DEFAULT 0 CHECK(typeof(spent_amount) = 'integer' AND spent_amount >= 0),
    carried_over INTEGER NOT NULL DEFAULT 0 CHECK(typeof(carried_over) = 'integer' AND carried_over >= 0),
    carried_excess INTEGER NOT NULL DEFAULT 0 CHECK(typeof(carried_excess) = 'integer' AND carried_excess >= 0),
    final_amount INTEGER NOT NULL CHECK(typeof(final_amount) = 'integer'),
    status TEXT NOT NULL DEFAULT 'active' CHECK(status IN ('active', 'closed')),
    created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP,
    closed_at TEXT,
    FOREIGN KEY(limit_id) REFERENCES limits(id) ON DELETE RESTRICT,
    UNIQUE(limit_id, period_start),
    CHECK(period_end >= period_start),
    CHECK(final_amount = limit_amount + carried_over - carried_excess),
    CHECK((status = 'active' AND closed_at IS NULL) OR (status = 'closed' AND closed_at IS NOT NULL))
);

CREATE TABLE limit_notifications (
    id INTEGER PRIMARY KEY,
    limit_id INTEGER NOT NULL,
    threshold_percent INTEGER NOT NULL CHECK(typeof(threshold_percent) = 'integer' AND threshold_percent BETWEEN 1 AND 100),
    is_enabled INTEGER NOT NULL DEFAULT 1 CHECK(is_enabled IN (0, 1)),
    created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY(limit_id) REFERENCES limits(id) ON DELETE CASCADE,
    UNIQUE(limit_id, threshold_percent)
);

CREATE TABLE notification_settings (
    id INTEGER PRIMARY KEY,
    notification_type TEXT NOT NULL UNIQUE CHECK(notification_type IN ('limit_warning', 'goal_completed', 'low_balance')),
    in_app_enabled INTEGER NOT NULL DEFAULT 1 CHECK(in_app_enabled IN (0, 1)),
    system_enabled INTEGER NOT NULL DEFAULT 1 CHECK(system_enabled IN (0, 1)),
    updated_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP
);

CREATE TABLE notification_history (
    id INTEGER PRIMARY KEY,
    notification_type TEXT NOT NULL CHECK(notification_type IN ('limit_warning', 'goal_completed', 'low_balance')),
    limit_period_id INTEGER,
    threshold_percent INTEGER,
    goal_id INTEGER,
    account_id INTEGER,
    title TEXT NOT NULL CHECK(length(trim(title)) > 0),
    message TEXT NOT NULL CHECK(length(trim(message)) > 0),
    is_read INTEGER NOT NULL DEFAULT 0 CHECK(is_read IN (0, 1)),
    created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP,
    read_at TEXT,
    FOREIGN KEY(limit_period_id) REFERENCES limit_periods(id) ON DELETE RESTRICT,
    FOREIGN KEY(goal_id) REFERENCES goals(id) ON DELETE RESTRICT,
    FOREIGN KEY(account_id) REFERENCES accounts(id) ON DELETE RESTRICT,
    CHECK(
        (notification_type = 'limit_warning'
         AND limit_period_id IS NOT NULL
         AND threshold_percent IS NOT NULL
         AND typeof(threshold_percent) = 'integer'
         AND threshold_percent BETWEEN 1 AND 100
         AND goal_id IS NULL AND account_id IS NULL)
        OR
        (notification_type = 'goal_completed'
         AND goal_id IS NOT NULL
         AND limit_period_id IS NULL AND threshold_percent IS NULL AND account_id IS NULL)
        OR
        (notification_type = 'low_balance'
         AND account_id IS NOT NULL
         AND limit_period_id IS NULL AND threshold_percent IS NULL AND goal_id IS NULL)
    ),
    CHECK((is_read = 0 AND read_at IS NULL) OR (is_read = 1 AND read_at IS NOT NULL))
);

CREATE UNIQUE INDEX idx_unique_limit_notification
ON notification_history(limit_period_id, threshold_percent)
WHERE notification_type = 'limit_warning';

CREATE TABLE audit_log (
    id INTEGER PRIMARY KEY,
    entity_type TEXT NOT NULL CHECK(entity_type IN ('account', 'category', 'operation', 'transfer', 'goal', 'operation_template', 'limit')),
    entity_id INTEGER NOT NULL CHECK(entity_id > 0),
    action TEXT NOT NULL CHECK(action IN ('create', 'update', 'delete', 'archive', 'restore')),
    old_values TEXT,
    new_values TEXT,
    created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP
);

CREATE INDEX idx_operations_account_date ON operations(account_id, operation_date);
CREATE INDEX idx_operations_category_date ON operations(category_id, operation_date);
CREATE INDEX idx_operations_template ON operations(template_id);

CREATE INDEX idx_transfers_from_account_date ON transfers(from_account_id, transfer_date);
CREATE INDEX idx_transfers_to_account_date ON transfers(to_account_id, transfer_date);

CREATE INDEX idx_operation_templates_account ON operation_templates(account_id);
CREATE INDEX idx_operation_templates_category ON operation_templates(category_id);

CREATE INDEX idx_limits_category ON limits(category_id);
CREATE INDEX idx_limit_periods_dates ON limit_periods(period_start, period_end);

CREATE INDEX idx_notification_history_limit_period ON notification_history(limit_period_id);
CREATE INDEX idx_notification_history_goal ON notification_history(goal_id);
CREATE INDEX idx_notification_history_account ON notification_history(account_id);
CREATE INDEX idx_notification_history_created ON notification_history(created_at);

CREATE INDEX idx_audit_log_entity ON audit_log(entity_type, entity_id);
CREATE INDEX idx_audit_log_created ON audit_log(created_at);

INSERT OR IGNORE INTO notification_settings (
    notification_type, in_app_enabled, system_enabled
)
VALUES
    ('limit_warning', 1, 1),
    ('goal_completed', 1, 1),
    ('low_balance', 1, 1);
