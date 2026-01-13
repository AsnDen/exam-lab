CREATE TABLE IF NOT EXISTS users(
	user_id BIGINT GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
	name TEXT NOT NULL,
	email TEXT NOT NULL UNIQUE,
	role TEXT CHECK (role IN ('admin', 'manager', 'customer')),
	password_hash TEXT NOT NULL,
	loyalty_level INT CHECK (loyalty_level IN (0, 1))
);

CREATE TABLE IF NOT EXISTS products(
	product_id BIGINT GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
	name TEXT NOT NULL,
	price DECIMAL(12,2) CHECK (price >= 0) NOT NULL,
	stock_quantity INT CHECK (stock_quantity >= 0)
);

CREATE TABLE IF NOT EXISTS orders(
	order_id BIGINT GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
	user_id BIGINT NOT NULL,
	FOREIGN KEY (user_id) REFERENCES users(user_id),
	status TEXT CHECK (status IN ('pending', 'completed', 'canceled', 'returned')),
	total_price DECIMAL(14,2) NOT NULL,
	order_date TIMESTAMPTZ NOT NULL
);

CREATE TABLE IF NOT EXISTS order_items(
	order_item_id BIGINT GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
	order_id BIGINT NOT NULL,
	FOREIGN KEY (order_id) REFERENCES orders(order_id),
	product_id BIGINT NOT NULL,
	FOREIGN KEY (product_id) REFERENCES products(product_id),
	quantity INT CHECK (quantity > 0),
	price DECIMAL(12,2) CHECK (price >= 0) NOT NULL
);

CREATE TABLE IF NOT EXISTS order_status_history(
	history_id BIGINT GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
	order_id BIGINT NOT NULL,
	FOREIGN KEY (order_id) REFERENCES orders(order_id),
	old_status TEXT NOT NULL,
	new_status TEXT NOT NULL,
	changed_at TIMESTAMPTZ NOT NULL,
	changed_by BIGINT NOT NULL,
	FOREIGN KEY (changed_by) REFERENCES users(user_id)
);

CREATE TABLE IF NOT EXISTS audit_log(
	log_id BIGINT GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
	entity_type TEXT CHECK (entity_type IN ('order', 'product', 'user')),
	entity_id BIGINT NOT NULL,
	operation TEXT CHECK (operation IN ('insert', 'update', 'delete')),
	performed_by BIGINT,
	performed_at TIMESTAMPTZ NOT NULL
);

---------------------

CREATE OR REPLACE PROCEDURE createOrder(p_user_id BIGINT, p_product_ids BIGINT[], p_quantities INT[])
LANGUAGE plpgsql
AS $$
DECLARE
	i INT;
	v_total_price DECIMAL(14,2) := 0;
	v_current_price DECIMAL(12, 2);
	v_current_quantity INT;
	v_order_id BIGINT;
BEGIN
	
	IF array_length(p_product_ids, 1) <> array_length(p_quantities, 1) THEN
		RAISE EXCEPTION 'Product list does not match with quantities list';
	END IF;
	
	INSERT INTO orders (user_id, status, total_price, order_date)
	VALUES (p_user_id, 'pending', 0, now())
	RETURNING order_id INTO v_order_id;
	
	FOR i IN 1..array_length(p_product_ids, 1) LOOP
		
		SELECT price, stock_quantity
		INTO v_current_price, v_current_quantity
		FROM products
		WHERE product_id = p_product_ids[i]
		FOR UPDATE;
		
		INSERT INTO order_items (order_id, product_id, quantity, price)
		VALUES (v_order_id, p_product_ids[i], p_quantities[i], v_current_price);
	
		UPDATE products 
		SET stock_quantity = stock_quantity - p_quantities[i]
		WHERE product_id = p_product_ids[i];
		
		v_total_price := v_total_price + (v_current_price * p_quantities[i]);
		
	END LOOP;
	
	UPDATE orders 
	SET total_price = v_total_price 
	WHERE order_id = v_order_id;
END;
$$;

--------------

CREATE OR REPLACE FUNCTION fn_update_order_date()
RETURNS TRIGGER AS $$
BEGIN
    IF OLD.status IS DISTINCT FROM NEW.status THEN
        NEW.order_date := now();
    END IF;
    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE OR REPLACE TRIGGER trg_update_order_date
BEFORE UPDATE ON orders
FOR EACH ROW
EXECUTE FUNCTION fn_update_order_date();

CREATE OR REPLACE FUNCTION fn_recalculate_orders_total()
RETURNS TRIGGER AS $$
BEGIN
    UPDATE order_items
    SET price = NEW.price
    FROM orders
    WHERE order_items.product_id = NEW.product_id
      AND order_items.order_id = orders.order_id
      AND orders.status = 'pending';

    UPDATE orders
    SET total_price = (
        SELECT SUM(quantity * price)
        FROM order_items
        WHERE order_items.order_id = orders.order_id
    )
    WHERE order_id IN (
        SELECT order_id 
        FROM order_items 
        WHERE product_id = NEW.product_id
    )
    AND status = 'pending';

    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE OR REPLACE TRIGGER trg_product_price_change
AFTER UPDATE OF price ON products
FOR EACH ROW
EXECUTE FUNCTION fn_recalculate_orders_total();

CREATE OR REPLACE FUNCTION fn_log_status_history()
RETURNS TRIGGER AS $$
BEGIN
    IF OLD.status IS DISTINCT FROM NEW.status THEN
        INSERT INTO order_status_history (
            order_id,
            old_status,
            new_status,
            changed_at,
            changed_by
        )
        VALUES (
            NEW.order_id,
            OLD.status,
            NEW.status,
            now(),
            NEW.user_id
        );
    END IF;
    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE OR REPLACE TRIGGER trg_log_status_history
AFTER UPDATE OF status ON orders
FOR EACH ROW
EXECUTE FUNCTION fn_log_status_history();

----------

CREATE OR REPLACE PROCEDURE update_order_status(
    p_order_id BIGINT,
    p_new_status TEXT,
    p_changed_by BIGINT
)
LANGUAGE plpgsql
AS $$
BEGIN
    IF NOT EXISTS (SELECT 1 FROM orders WHERE order_id = p_order_id) THEN
        RAISE EXCEPTION 'Order with ID % was not found', p_order_id;
    END IF;

    UPDATE orders
    SET status = p_new_status
    WHERE order_id = p_order_id;
END;
$$;

--------

CREATE OR REPLACE FUNCTION getOrderStatusHistory(p_order_id BIGINT)
RETURNS TABLE (
    history_id BIGINT,
    old_status TEXT,
    new_status TEXT,
    changed_at TIMESTAMPTZ,
    changed_by_name TEXT
) 
AS $$
BEGIN
    RETURN QUERY
    SELECT 
        h.history_id,
        h.old_status,
        h.new_status,
        h.changed_at,
        u.name AS changed_by_name
    FROM order_status_history h
    LEFT JOIN users u ON h.changed_by = u.user_id
    WHERE h.order_id = p_order_id
    ORDER BY h.changed_at ASC;
END;
$$ LANGUAGE plpgsql;



CREATE OR REPLACE FUNCTION getOrderStatus(p_order_id BIGINT)
RETURNS TEXT
AS $$
DECLARE
    v_status TEXT;
BEGIN
    SELECT status INTO v_status
    FROM orders
    WHERE order_id = p_order_id;

    RETURN v_status;
END;
$$ LANGUAGE plpgsql;


CREATE OR REPLACE FUNCTION getUserOrderCount()
RETURNS TABLE (
    user_name TEXT,
    order_count BIGINT
) 
AS $$
BEGIN
    RETURN QUERY
    SELECT 
        u.name, 
        COUNT(o.order_id)
    FROM users u
    LEFT JOIN orders o ON u.user_id = o.user_id
    GROUP BY u.user_id, u.name
    ORDER BY order_count DESC;
END;
$$ LANGUAGE plpgsql;

CREATE OR REPLACE FUNCTION getTotalSpentByUser(p_user_id BIGINT)
RETURNS DECIMAL(14,2)
AS $$
DECLARE
    v_total_spent DECIMAL(14,2);
BEGIN
    SELECT SUM(total_price) INTO v_total_spent
    FROM orders
    WHERE user_id = p_user_id 
      AND status = 'completed';

    RETURN COALESCE(v_total_spent, 0);
END;
$$ LANGUAGE plpgsql;


CREATE OR REPLACE FUNCTION canReturnOrder(p_order_id BIGINT)
RETURNS BOOLEAN
AS $$
DECLARE
    v_status TEXT;
    v_order_date TIMESTAMPTZ;
    v_is_allowed BOOLEAN;
BEGIN
    SELECT status, order_date INTO v_status, v_order_date
    FROM orders
    WHERE order_id = p_order_id;

    IF NOT FOUND THEN
        RETURN FALSE;
    END IF;

    IF v_status = 'completed' AND v_order_date >= (now() - INTERVAL '30 days') THEN
        v_is_allowed := TRUE;
    ELSE
        v_is_allowed := FALSE;
    END IF;

    RETURN v_is_allowed;
END;
$$ LANGUAGE plpgsql;

-----


CREATE OR REPLACE FUNCTION fn_audit_generic_logger()
RETURNS TRIGGER AS $$
DECLARE
    v_entity_id BIGINT;
	v_user_id BIGINT := current_setting('myapp.current_user_id')::BIGINT;
BEGIN
    IF (TG_OP = 'DELETE') THEN
        CASE TG_TABLE_NAME
            WHEN 'products' THEN v_entity_id := OLD.product_id;
            WHEN 'orders'   THEN v_entity_id := OLD.order_id;
            WHEN 'users'    THEN v_entity_id := OLD.user_id;
        END CASE;
    ELSE
        CASE TG_TABLE_NAME
            WHEN 'products' THEN v_entity_id := NEW.product_id;
            WHEN 'orders'   THEN v_entity_id := NEW.order_id;
            WHEN 'users'    THEN v_entity_id := NEW.user_id;
        END CASE;
    END IF;

    INSERT INTO audit_log (
        entity_type, 
        entity_id, 
        operation, 
        performed_by, 
        performed_at
    )
    VALUES (
	
        TRIM(TRAILING 's' FROM TG_TABLE_NAME), 
        v_entity_id, 
        LOWER(TG_OP), 
        COALESCE(v_user_id, 0),
        now()
    );

    IF (TG_OP = 'DELETE') THEN RETURN OLD; ELSE RETURN NEW; END IF;
END;
$$ LANGUAGE plpgsql;


CREATE  OR REPLACE TRIGGER trg_audit_products
AFTER INSERT OR UPDATE OR DELETE ON products
FOR EACH ROW EXECUTE FUNCTION fn_audit_generic_logger();

CREATE OR REPLACE TRIGGER trg_audit_orders
AFTER INSERT OR UPDATE ON orders
FOR EACH ROW EXECUTE FUNCTION fn_audit_generic_logger();

CREATE OR REPLACE TRIGGER trg_audit_users
AFTER DELETE ON users
FOR EACH ROW EXECUTE FUNCTION fn_audit_generic_logger();

CREATE OR REPLACE FUNCTION getAuditLogByUser(p_user_id BIGINT)
RETURNS TABLE (
    log_id BIGINT,
    entity_type TEXT,
    entity_id BIGINT,
    operation TEXT,
    performed_at TIMESTAMPTZ
)
AS $$
BEGIN
    RETURN QUERY
    SELECT 
        a.log_id,
        a.entity_type,
        a.entity_id,
        a.operation,
        a.performed_at
    FROM audit_log a
    WHERE a.performed_by = p_user_id
    ORDER BY a.performed_at DESC;
END;
$$ LANGUAGE plpgsql;
